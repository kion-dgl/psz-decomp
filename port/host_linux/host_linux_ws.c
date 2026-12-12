/* Native Linux POSIX + OpenSSL RFC 6455 WebSocket client for Phantasy Star Zero.
 * Implements the full psz_net_ws.h protocol v1 (ws:// and wss:// via OpenSSL).
 */
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "cJSON.h"
#include "psz_net_ws.h"

#define WS_Q_CAP   64
#define WS_EV_MAX  2048

typedef struct {
    uint32_t len;
    uint8_t  data[WS_EV_MAX];
} WsEvent;

static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static WsEvent   g_q[WS_Q_CAP];
static int       g_q_head = 0, g_q_tail = 0, g_q_cnt = 0;
static char      g_server_url[512] = PSZ_DEFAULT_NET_SERVER;
static int       g_fd = -1;
static SSL_CTX  *g_ssl_ctx = NULL;
static SSL      *g_ssl = NULL;
static pthread_t g_thr;
static int       g_thr_running = 0;
static volatile int g_stop = 0;
static int       g_role = 0; /* 0=idle, 1=scan, 2=host, 3=join */
static char      g_path_suffix[256] = "";
static uint8_t   g_host_beacon[80];
static uint32_t  g_host_beacon_len = 0;
static char      g_room_ids[8][40];
static int       g_room_count = 0;

static void q_push_locked(const uint8_t *buf, uint32_t len) {
    if (len == 0 || len > WS_EV_MAX) return;
    if (g_q_cnt < WS_Q_CAP) {
        g_q[g_q_tail].len = len;
        memcpy(g_q[g_q_tail].data, buf, len);
        g_q_tail = (g_q_tail + 1) % WS_Q_CAP;
        g_q_cnt++;
    }
}

static int b64_decode(const char *src, uint8_t *dst, int cap) {
    static const int8_t T[256] = {
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
        52,53,54,55,56,57,58,59,60,61,-1,-1,-1, 0,-1,-1,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
        15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
        -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
        41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1
    };
    int out = 0, val = 0, bits = -8;
    for (; *src; src++) {
        uint8_t c = (uint8_t)*src;
        if (c == '=') break;
        int d = T[c];
        if (d < 0) continue;
        val = (val << 6) | d;
        bits += 6;
        if (bits >= 0) {
            if (out < cap) dst[out++] = (uint8_t)((val >> bits) & 0xff);
            bits -= 8;
        }
    }
    return out;
}

static void b64_encode(const uint8_t *in, int len, char *out) {
    static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int o = 0;
    for (int i = 0; i < len; i += 3) {
        int rem = len - i;
        uint32_t v = ((uint32_t)in[i] << 16)
                   | (rem > 1 ? ((uint32_t)in[i + 1] << 8) : 0u)
                   | (rem > 2 ? (uint32_t)in[i + 2] : 0u);
        out[o++] = T[(v >> 18) & 63];
        out[o++] = T[(v >> 12) & 63];
        out[o++] = (rem > 1) ? T[(v >> 6) & 63] : '=';
        out[o++] = (rem > 2) ? T[v & 63] : '=';
    }
    out[o] = '\0';
}

static int io_read_exact(uint8_t *buf, size_t n) {
    size_t got = 0;
    while (got < n && !g_stop) {
        ssize_t r;
        if (g_ssl) r = SSL_read(g_ssl, buf + got, (int)(n - got));
        else       r = recv(g_fd, buf + got, n - got, 0);
        if (r > 0) {
            got += (size_t)r;
        } else {
            if (!g_ssl && r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
            if (g_ssl) {
                int err = SSL_get_error(g_ssl, (int)r);
                if (err == SSL_ERROR_WANT_READ || err == SSL_ERROR_WANT_WRITE) continue;
            }
            return -1;
        }
    }
    return (got == n) ? 0 : -1;
}

static int io_write_all(const uint8_t *buf, size_t n) {
    if (g_fd < 0 || g_stop) return -1;
    size_t sent = 0;
    while (sent < n) {
        if (g_fd < 0 || g_stop) return -1;
        ssize_t r;
        if (g_ssl) r = SSL_write(g_ssl, buf + sent, (int)(n - sent));
        else       r = send(g_fd, buf + sent, n - sent, MSG_NOSIGNAL);
        if (r > 0) sent += (size_t)r;
        else return -1;
    }
    return 0;
}

static int ws_send_frame_locked(uint8_t opcode, const uint8_t *payload, size_t len) {
    if (g_fd < 0) return -1;
    uint8_t hdr[14];
    size_t hlen = 0;
    hdr[hlen++] = (uint8_t)(0x80u | (opcode & 0x0fu));
    if (len < 126) {
        hdr[hlen++] = (uint8_t)(0x80u | len);
    } else if (len < 65536) {
        hdr[hlen++] = (uint8_t)(0x80u | 126u);
        hdr[hlen++] = (uint8_t)(len >> 8);
        hdr[hlen++] = (uint8_t)(len & 0xffu);
    } else {
        return -1;
    }
    uint8_t mask[4];
    RAND_bytes(mask, 4);
    memcpy(hdr + hlen, mask, 4);
    hlen += 4;

    uint8_t *frame = (uint8_t *)malloc(hlen + len);
    if (!frame) return -1;
    memcpy(frame, hdr, hlen);
    for (size_t i = 0; i < len; i++) frame[hlen + i] = payload[i] ^ mask[i & 3u];
    int rc = io_write_all(frame, hlen + len);
    free(frame);
    return rc;
}

static void handle_text_msg(const char *json_str) {
    cJSON *root = cJSON_Parse(json_str);
    if (!root) return;
    const cJSON *t = cJSON_GetObjectItemCaseSensitive(root, "t");
    if (!cJSON_IsString(t) || !t->valuestring) { cJSON_Delete(root); return; }

    pthread_mutex_lock(&g_mu);
    if (strcmp(t->valuestring, "rooms") == 0) {
        const cJSON *rooms = cJSON_GetObjectItemCaseSensitive(root, "rooms");
        uint8_t ev[2 + 4 * 80];
        memset(ev, 0, sizeof(ev));
        ev[0] = PSZ_WS_EV_ROOMS;
        int cnt = 0;
        if (cJSON_IsArray(rooms)) {
            int n = cJSON_GetArraySize(rooms);
            if (n > 4) n = 4;
            for (int i = 0; i < n; i++) {
                const cJSON *r = cJSON_GetArrayItem(rooms, i);
                const cJSON *id = cJSON_GetObjectItemCaseSensitive(r, "id");
                const cJSON *bc = cJSON_GetObjectItemCaseSensitive(r, "beacon");
                if (!cJSON_IsString(id) || !cJSON_IsString(bc)) continue;
                snprintf(g_room_ids[cnt], sizeof(g_room_ids[cnt]), "%s", id->valuestring);
                b64_decode(bc->valuestring, ev + 2 + cnt * 80, 80);
                cnt++;
            }
        }
        g_room_count = cnt;
        ev[1] = (uint8_t)cnt;
        q_push_locked(ev, (uint32_t)(2 + cnt * 80));
    } else if (strcmp(t->valuestring, "hosted") == 0) {
        uint8_t ev[2] = { PSZ_WS_EV_HOSTED, 0 };
        q_push_locked(ev, 2);
        if (g_host_beacon_len > 0) {
            char b64[160];
            char json[256];
            b64_encode(g_host_beacon, g_host_beacon_len, b64);
            int jn = snprintf(json, sizeof(json), "{\"t\":\"beacon\",\"beacon\":\"%s\"}", b64);
            if (jn > 0 && jn < (int)sizeof(json)) ws_send_frame_locked(0x1, (const uint8_t *)json, (size_t)jn);
        }
    } else if (strcmp(t->valuestring, "joined") == 0) {
        const cJSON *slot = cJSON_GetObjectItemCaseSensitive(root, "slot");
        if (!cJSON_IsNumber(slot)) slot = cJSON_GetObjectItemCaseSensitive(root, "aid");
        uint8_t ev[2] = {
            PSZ_WS_EV_JOINED,
            (uint8_t)(cJSON_IsNumber(slot) ? slot->valueint : 1)
        };
        q_push_locked(ev, 2);
    } else if (strcmp(t->valuestring, "peer_join") == 0) {
        const cJSON *slot = cJSON_GetObjectItemCaseSensitive(root, "slot");
        if (!cJSON_IsNumber(slot)) slot = cJSON_GetObjectItemCaseSensitive(root, "aid");
        uint8_t ev[2] = { PSZ_WS_EV_PEER_JOIN, (uint8_t)(cJSON_IsNumber(slot) ? slot->valueint : 1) };
        q_push_locked(ev, 2);
    } else if (strcmp(t->valuestring, "peer_leave") == 0) {
        const cJSON *slot = cJSON_GetObjectItemCaseSensitive(root, "slot");
        if (!cJSON_IsNumber(slot)) slot = cJSON_GetObjectItemCaseSensitive(root, "aid");
        uint8_t ev[2] = { PSZ_WS_EV_PEER_LEAVE, (uint8_t)(cJSON_IsNumber(slot) ? slot->valueint : 1) };
        q_push_locked(ev, 2);
    }
    pthread_mutex_unlock(&g_mu);
    cJSON_Delete(root);
}

static void close_conn_locked(void) {
    if (g_ssl) { SSL_shutdown(g_ssl); SSL_free(g_ssl); g_ssl = NULL; }
    if (g_ssl_ctx) { SSL_CTX_free(g_ssl_ctx); g_ssl_ctx = NULL; }
    if (g_fd >= 0) { close(g_fd); g_fd = -1; }
}

static void *ws_thread_fn(void *arg) {
    (void)arg;
    char base[512], suffix[256];
    int role;
    uint8_t beacon[80];
    uint32_t blen;
    pthread_mutex_lock(&g_mu);
    snprintf(base, sizeof(base), "%s", g_server_url);
    snprintf(suffix, sizeof(suffix), "%s", g_path_suffix);
    role = g_role;
    memcpy(beacon, g_host_beacon, sizeof(beacon));
    blen = g_host_beacon_len;
    pthread_mutex_unlock(&g_mu);

    int use_tls = 0;
    const char *p = base;
    if (strncmp(p, "wss://", 6) == 0) { use_tls = 1; p += 6; }
    else if (strncmp(p, "ws://", 5) == 0) { use_tls = 0; p += 5; }
    else if (strncmp(p, "https://", 8) == 0) { use_tls = 1; p += 8; }
    else if (strncmp(p, "http://", 7) == 0) { use_tls = 0; p += 7; }

    char host[256], base_path[256] = "";
    int port = use_tls ? 443 : 80;
    const char *slash = strchr(p, '/');
    size_t hlen = slash ? (size_t)(slash - p) : strlen(p);
    if (hlen >= sizeof(host)) hlen = sizeof(host) - 1;
    memcpy(host, p, hlen);
    host[hlen] = '\0';
    if (slash) snprintf(base_path, sizeof(base_path), "%s", slash);
    size_t bplen = strlen(base_path);
    while (bplen > 0 && base_path[bplen - 1] == '/') base_path[--bplen] = '\0';
    char *colon = strchr(host, ':');
    if (colon) { *colon = '\0'; port = atoi(colon + 1); }

    char full_path[512];
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, suffix);

    char port_str[16];
    snprintf(port_str, sizeof(port_str), "%d", port);
    struct addrinfo hints, *res = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port_str, &hints, &res) != 0 || !res) goto fail;

    int fd = -1;
    for (struct addrinfo *ai = res; ai; ai = ai->ai_next) {
        fd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (fd < 0) continue;
        struct timeval tv; tv.tv_sec = 5; tv.tv_usec = 0;
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        if (connect(fd, ai->ai_addr, ai->ai_addrlen) == 0) break;
        close(fd);
        fd = -1;
    }
    freeaddrinfo(res);
    if (fd < 0) goto fail;

    pthread_mutex_lock(&g_mu);
    g_fd = fd;
    if (use_tls) {
        g_ssl_ctx = SSL_CTX_new(TLS_client_method());
        if (!g_ssl_ctx) { close_conn_locked(); pthread_mutex_unlock(&g_mu); goto fail; }
        SSL_CTX_set_default_verify_paths(g_ssl_ctx);
        g_ssl = SSL_new(g_ssl_ctx);
        SSL_set_tlsext_host_name(g_ssl, host);
        SSL_set_fd(g_ssl, fd);
        if (SSL_connect(g_ssl) != 1) { close_conn_locked(); pthread_mutex_unlock(&g_mu); goto fail; }
    }
    pthread_mutex_unlock(&g_mu);

    uint8_t key_raw[16];
    char key_b64[32];
    RAND_bytes(key_raw, 16);
    b64_encode(key_raw, 16, key_b64);

    char req[1024];
    int rlen = snprintf(req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: %s\r\n"
        "Sec-WebSocket-Version: 13\r\n\r\n",
        full_path, host, key_b64);
    if (io_write_all((const uint8_t *)req, (size_t)rlen) != 0) goto fail;

    char resp[2048];
    size_t rpos = 0;
    while (rpos + 1 < sizeof(resp)) {
        uint8_t ch = 0;
        if (io_read_exact(&ch, 1) != 0) goto fail;
        resp[rpos++] = (char)ch;
        resp[rpos] = '\0';
        if (rpos >= 4 && memcmp(resp + rpos - 4, "\r\n\r\n", 4) == 0) break;
    }
    if (!strstr(resp, " 101 ")) goto fail;

    if (role == 2) {
        char b64[128];
        b64_encode(beacon, (int)(blen ? blen : 80u), b64);
        char hello[256];
        int h = snprintf(hello, sizeof(hello), "{\"t\":\"beacon\",\"beacon\":\"%s\"}", b64);
        pthread_mutex_lock(&g_mu);
        ws_send_frame_locked(0x1, (const uint8_t *)hello, (size_t)h);
        pthread_mutex_unlock(&g_mu);
    }

    uint8_t msg[WS_EV_MAX + 1];
    while (!g_stop) {
        uint8_t h2[2];
        if (io_read_exact(h2, 2) != 0) break;
        uint8_t opcode = h2[0] & 0x0fu;
        int masked = (h2[1] & 0x80u) != 0;
        uint64_t plen = h2[1] & 0x7fu;
        if (plen == 126) {
            uint8_t e[2];
            if (io_read_exact(e, 2) != 0) break;
            plen = ((uint64_t)e[0] << 8) | e[1];
        } else if (plen == 127) {
            uint8_t e[8];
            if (io_read_exact(e, 8) != 0) break;
            plen = 0;
            for (int i = 0; i < 8; i++) plen = (plen << 8) | e[i];
        }
        uint8_t mkey[4] = {0, 0, 0, 0};
        if (masked && io_read_exact(mkey, 4) != 0) break;

        if (plen <= WS_EV_MAX) {
            if (plen > 0 && io_read_exact(msg, (size_t)plen) != 0) break;
            if (masked) {
                for (size_t i = 0; i < (size_t)plen; i++) msg[i] ^= mkey[i & 3u];
            }
            if (opcode == 0x1) {
                msg[plen] = '\0';
                handle_text_msg((const char *)msg);
            } else if (opcode == 0x2) {
                /* Wire format from relay: [from_slot, ...payload].
                 * net_wm_shim.c expects [PSZ_WS_EV_DATA, from_slot, dlen_lo, dlen_hi, ...payload] (#74). */
                uint8_t ev[WS_EV_MAX];
                if (plen >= 2 && plen + 3 <= WS_EV_MAX) {
                    uint16_t dlen = (uint16_t)(plen - 1);
                    ev[0] = PSZ_WS_EV_DATA;
                    ev[1] = msg[0];
                    ev[2] = (uint8_t)(dlen & 0xffu);
                    ev[3] = (uint8_t)((dlen >> 8) & 0xffu);
                    memcpy(ev + 4, msg + 1, (size_t)dlen);
                    pthread_mutex_lock(&g_mu);
                    q_push_locked(ev, (uint32_t)(4u + dlen));
                    pthread_mutex_unlock(&g_mu);
                }
            } else if (opcode == 0x8) {
                break;
            } else if (opcode == 0x9) {
                pthread_mutex_lock(&g_mu);
                ws_send_frame_locked(0xA, msg, (size_t)plen);
                pthread_mutex_unlock(&g_mu);
            }
        } else {
            uint8_t drain[256];
            uint64_t rem = plen;
            while (rem > 0) {
                size_t chunk = rem > sizeof(drain) ? sizeof(drain) : (size_t)rem;
                if (io_read_exact(drain, chunk) != 0) break;
                rem -= chunk;
            }
            if (rem > 0) break;
        }
    }

fail:
    pthread_mutex_lock(&g_mu);
    close_conn_locked();
    if (g_role != 0) {
        uint8_t disc[2] = { PSZ_WS_EV_DISCONNECTED, 2 };
        q_push_locked(disc, 2);
        g_role = 0;
    }
    pthread_mutex_unlock(&g_mu);
    return NULL;
}

static int start_conn(const char *path_suffix, int role) {
    psz_ws_disconnect();
    pthread_mutex_lock(&g_mu);
    g_q_head = g_q_tail = g_q_cnt = 0;
    g_stop = 0;
    g_role = role;
    snprintf(g_path_suffix, sizeof(g_path_suffix), "%s", path_suffix);
    g_thr_running = (pthread_create(&g_thr, NULL, ws_thread_fn, NULL) == 0);
    pthread_mutex_unlock(&g_mu);
    return g_thr_running ? 0 : -1;
}

void psz_ws_set_server(const char *base_url) {
    if (!base_url || !base_url[0]) return;
    pthread_mutex_lock(&g_mu);
    snprintf(g_server_url, sizeof(g_server_url), "%s", base_url);
    pthread_mutex_unlock(&g_mu);
}

const char *psz_ws_get_server(void) { return g_server_url; }

int psz_ws_host(const uint8_t *beacon, uint32_t beacon_len) {
    pthread_mutex_lock(&g_mu);
    memset(g_host_beacon, 0, sizeof(g_host_beacon));
    if (beacon && beacon_len > 0) {
        g_host_beacon_len = beacon_len > 80u ? 80u : beacon_len;
        memcpy(g_host_beacon, beacon, g_host_beacon_len);
    } else {
        g_host_beacon_len = 80u;
    }
    pthread_mutex_unlock(&g_mu);
    return start_conn("/ws/host", 2);
}

int psz_ws_scan(void) { return start_conn("/ws/scan", 1); }

int psz_ws_join(uint32_t room_idx) {
    char path[128];
    pthread_mutex_lock(&g_mu);
    if (room_idx >= (uint32_t)g_room_count || !g_room_ids[room_idx][0]) {
        pthread_mutex_unlock(&g_mu);
        return -1;
    }
    snprintf(path, sizeof(path), "/ws/join/%s", g_room_ids[room_idx]);
    pthread_mutex_unlock(&g_mu);
    return start_conn(path, 3);
}

void psz_ws_disconnect(void) {
    g_stop = 1;
    pthread_mutex_lock(&g_mu);
    g_role = 0;
    if (g_fd >= 0) shutdown(g_fd, SHUT_RDWR);
    int running = g_thr_running;
    g_thr_running = 0;
    pthread_mutex_unlock(&g_mu);
    if (running) pthread_join(g_thr, NULL);
}

void psz_ws_set_entry(int allow) {
    const char *msg = allow ? "{\"t\":\"entry\",\"allow\":true}" : "{\"t\":\"entry\",\"allow\":false}";
    pthread_mutex_lock(&g_mu);
    if (g_role == 2 && g_fd >= 0) {
        ws_send_frame_locked(0x1, (const uint8_t *)msg, strlen(msg));
    }
    pthread_mutex_unlock(&g_mu);
}

int psz_ws_send_binary(const uint8_t *data, uint32_t len) {
    if (!data || len == 0 || len > WS_EV_MAX) return -1;
    pthread_mutex_lock(&g_mu);
    int rc = ws_send_frame_locked(0x2, data, len);
    pthread_mutex_unlock(&g_mu);
    return (rc == 0) ? (int)len : -1;
}

int psz_ws_poll_event(uint8_t *out, uint32_t max_len) {
    if (!out || max_len == 0) return 0;
    pthread_mutex_lock(&g_mu);
    if (g_q_cnt == 0) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    uint32_t n = g_q[g_q_head].len;
    if (n > max_len) n = max_len;
    memcpy(out, g_q[g_q_head].data, n);
    g_q_head = (g_q_head + 1) % WS_Q_CAP;
    g_q_cnt--;
    pthread_mutex_unlock(&g_mu);
    return (int)n;
}
