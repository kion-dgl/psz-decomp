/* Native Linux POSIX + OpenSSL RFC 6455 WebSocket client for Phantasy Star Zero.
 * Implements the full psz_net_ws.h protocol v1 (ws:// and wss:// via OpenSSL).
 *
 * Fully non-blocking on the main game thread:
 * - getaddrinfo / connect / SSL_connect / HTTP 101 upgrade run off-thread without holding g_mu.
 * - All SSL_read & SSL_write I/O runs exclusively on the worker thread via a poll() loop
 *   watching both the socket fd and an internal wakeup pipe (zero OpenSSL thread races,
 *   zero 5-second SO_RCVTIMEO idle disconnects, zero main-thread frame stalls!).
 * - psz_ws_disconnect() bumps g_gen and wakes the worker thread without blocking pthread_join().
 */
#include <arpa/inet.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/tcp.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <poll.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#include "cJSON.h"
#include "psz_net_ws.h"

#define WS_Q_CAP    128
#define WS_TX_CAP   128
#define WS_EV_MAX   2048

typedef struct {
    uint32_t len;
    uint8_t  data[WS_EV_MAX];
} WsEvent;

typedef struct {
    uint8_t  opcode;
    uint32_t len;
    uint8_t  data[WS_EV_MAX];
} WsTxMsg;

typedef struct {
    uint32_t gen;
    int      role;
    int      wake_r;
    char     base_url[512];
    char     path_suffix[1536];
    uint8_t  beacon[80];
    uint32_t beacon_len;
} WsConnCtx;

static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static WsEvent   g_q[WS_Q_CAP];
static int       g_q_head = 0, g_q_tail = 0, g_q_cnt = 0;
static WsTxMsg   g_tx[WS_TX_CAP];
static int       g_tx_head = 0, g_tx_tail = 0, g_tx_cnt = 0;

static char      g_server_url[512] = PSZ_DEFAULT_NET_SERVER;
static uint32_t  g_gen = 0;
static int       g_role = 0; /* 0=idle, 1=scan, 2=host, 3=join */
static int       g_wake_w = -1;
static uint8_t   g_host_beacon[80];
static uint32_t  g_host_beacon_len = 0;
static char      g_room_ids[8][64];
static int       g_room_count = 0;

static char      g_my_fc[16] = "";
static char      g_my_name[32] = "";
static int       g_host_friends_only = 0;
static char      g_friends_csv[1024] = "";

static PszWsRoomMeta g_scanned_rooms[PSZ_WS_MAX_ROOMS];
static int           g_scanned_room_count = 0;
static PszWsRoomMeta g_friend_rooms[PSZ_WS_MAX_ROOMS];
static int           g_friend_room_count = 0;
static PszWsPeerMeta g_room_peers[PSZ_WS_MAX_PEERS];
static int           g_room_peer_count = 0;

static int           g_direct_armed = 0;
static char          g_direct_room_id[64] = "";
static uint8_t       g_direct_beacon[80];

static void ws_url_encode(const char *src, char *dst, size_t cap) {
    static const char hex[] = "0123456789ABCDEF";
    size_t o = 0;
    if (!dst || cap == 0) return;
    if (!src) { dst[0] = '\0'; return; }
    for (const unsigned char *p = (const unsigned char *)src; *p && o + 1 < cap; p++) {
        unsigned char c = *p;
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == ',') {
            dst[o++] = (char)c;
        } else if (o + 3 < cap) {
            dst[o++] = '%';
            dst[o++] = hex[(c >> 4) & 0xf];
            dst[o++] = hex[c & 0xf];
        } else {
            break;
        }
    }
    dst[o] = '\0';
}

static void wake_worker_locked(void) {
    if (g_wake_w >= 0) {
        uint8_t b = 1;
        ssize_t r = write(g_wake_w, &b, 1);
        (void)r;
    }
}

static void q_push_locked(const uint8_t *buf, uint32_t len) {
    if (len == 0 || len > WS_EV_MAX) return;
    if (g_q_cnt >= WS_Q_CAP) {
        g_q_head = (g_q_head + 1) % WS_Q_CAP;
        g_q_cnt--;
    }
    g_q[g_q_tail].len = len;
    memcpy(g_q[g_q_tail].data, buf, len);
    g_q_tail = (g_q_tail + 1) % WS_Q_CAP;
    g_q_cnt++;
}

static int tx_push_locked(uint8_t opcode, const uint8_t *buf, uint32_t len) {
    if (len > WS_EV_MAX) return -1;
    if (g_tx_cnt >= WS_TX_CAP) {
        g_tx_head = (g_tx_head + 1) % WS_TX_CAP;
        g_tx_cnt--;
    }
    g_tx[g_tx_tail].opcode = opcode;
    g_tx[g_tx_tail].len = len;
    if (len > 0 && buf) memcpy(g_tx[g_tx_tail].data, buf, len);
    g_tx_tail = (g_tx_tail + 1) % WS_TX_CAP;
    g_tx_cnt++;
    wake_worker_locked();
    return 0;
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

static int gen_alive(uint32_t gen) {
    pthread_mutex_lock(&g_mu);
    int alive = (gen == g_gen && g_role != 0);
    pthread_mutex_unlock(&g_mu);
    return alive;
}

static void drain_wake_pipe(int wake_r) {
    if (wake_r < 0) return;
    uint8_t tmp[64];
    while (read(wake_r, tmp, sizeof(tmp)) > 0) {}
}

/* Blocking write used during handshake and exclusively on the worker thread. */
static int io_write_all(int fd, SSL *ssl, uint32_t gen, const uint8_t *buf, size_t n) {
    size_t sent = 0;
    while (sent < n) {
        if (!gen_alive(gen)) return -1;
        ssize_t r;
        if (ssl) r = SSL_write(ssl, buf + sent, (int)(n - sent));
        else     r = send(fd, buf + sent, n - sent, MSG_NOSIGNAL);
        if (r > 0) {
            sent += (size_t)r;
        } else {
            if (!ssl && r < 0 && (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)) {
                struct pollfd pfd = { fd, POLLOUT, 0 };
                if (poll(&pfd, 1, 100) < 0 && errno != EINTR) return -1;
                continue;
            }
            if (ssl) {
                int err = SSL_get_error(ssl, (int)r);
                if (err == SSL_ERROR_WANT_WRITE || err == SSL_ERROR_WANT_READ) {
                    struct pollfd pfd = { fd, (short)(err == SSL_ERROR_WANT_READ ? POLLIN : POLLOUT), 0 };
                    if (poll(&pfd, 1, 100) < 0 && errno != EINTR) return -1;
                    continue;
                }
                if (err == SSL_ERROR_SYSCALL && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) {
                    continue;
                }
            }
            return -1;
        }
    }
    return 0;
}

static int ws_send_frame(int fd, SSL *ssl, uint32_t gen, uint8_t opcode, const uint8_t *payload, size_t len) {
    if (fd < 0) return -1;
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
    if (RAND_bytes(mask, 4) != 1) {
        mask[0] = 0x5Au; mask[1] = 0xA5u; mask[2] = 0x3Cu; mask[3] = 0xC3u;
    }
    memcpy(hdr + hlen, mask, 4);
    hlen += 4;

    uint8_t stack_buf[256];
    uint8_t *frame = (hlen + len <= sizeof(stack_buf)) ? stack_buf : (uint8_t *)malloc(hlen + len);
    if (!frame) return -1;
    memcpy(frame, hdr, hlen);
    for (size_t i = 0; i < len; i++) frame[hlen + i] = payload[i] ^ mask[i & 3u];
    int rc = io_write_all(fd, ssl, gen, frame, hlen + len);
    if (frame != stack_buf) free(frame);
    return rc;
}

static int flush_tx_queue(int fd, SSL *ssl, uint32_t gen) {
    for (;;) {
        WsTxMsg m;
        int has = 0;
        pthread_mutex_lock(&g_mu);
        if (gen == g_gen && g_tx_cnt > 0) {
            m = g_tx[g_tx_head];
            g_tx_head = (g_tx_head + 1) % WS_TX_CAP;
            g_tx_cnt--;
            has = 1;
        }
        pthread_mutex_unlock(&g_mu);
        if (!has) return 0;
        if (ws_send_frame(fd, ssl, gen, m.opcode, m.data, m.len) != 0) return -1;
    }
}

/* Read exactly n bytes while pumping outbound tx queue, keepalive pings, & waking on disconnect. */
static int io_read_exact(int fd, SSL *ssl, int wake_r, uint32_t gen, int role, int ws_ready,
                         time_t *last_ping_ts, uint8_t *buf, size_t n) {
    size_t got = 0;
    while (got < n) {
        if (!gen_alive(gen)) return -1;
        if (ws_ready) {
            if (flush_tx_queue(fd, ssl, gen) != 0) return -1;
            if (last_ping_ts && (role == 2 || role == 3)) {
                time_t now = time(NULL);
                if (now - *last_ping_ts >= 12) {
                    *last_ping_ts = now;
                    if (role == 2) {
                        static const char k_ping[] = "{\"t\":\"ping\"}";
                        if (ws_send_frame(fd, ssl, gen, 0x1, (const uint8_t *)k_ping, sizeof(k_ping) - 1) != 0) return -1;
                    } else {
                        if (ws_send_frame(fd, ssl, gen, 0x9, (const uint8_t *)"", 0) != 0) return -1;
                    }
                }
            }
        }

        /* If SSL already has decrypted bytes buffered, read immediately without poll(). */
        int ssl_pend = (ssl != NULL && SSL_pending(ssl) > 0);
        if (!ssl_pend) {
            struct pollfd pfds[2];
            pfds[0].fd = fd;
            pfds[0].events = POLLIN;
            pfds[0].revents = 0;
            pfds[1].fd = wake_r;
            pfds[1].events = POLLIN;
            pfds[1].revents = 0;
            int pr = poll(pfds, (wake_r >= 0) ? 2 : 1, 100);
            if (pr < 0) {
                if (errno == EINTR) continue;
                return -1;
            }
            if (wake_r >= 0 && (pfds[1].revents & POLLIN)) {
                drain_wake_pipe(wake_r);
                if (!gen_alive(gen)) return -1;
                if (ws_ready && flush_tx_queue(fd, ssl, gen) != 0) return -1;
            }
            if (pfds[0].revents & (POLLERR | POLLHUP | POLLNVAL)) {
                if (!(pfds[0].revents & POLLIN)) return -1;
            }
            if (!(pfds[0].revents & POLLIN)) {
                continue;
            }
        }

        ssize_t r;
        if (ssl) r = SSL_read(ssl, buf + got, (int)(n - got));
        else     r = recv(fd, buf + got, n - got, 0);
        if (r > 0) {
            got += (size_t)r;
        } else if (r == 0) {
            return -1;
        } else {
            if (!ssl && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
            if (ssl) {
                int err = SSL_get_error(ssl, (int)r);
                if (err == SSL_ERROR_WANT_READ || err == SSL_ERROR_WANT_WRITE) continue;
                if (err == SSL_ERROR_SYSCALL && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
            }
            return -1;
        }
    }
    return 0;
}

static void handle_text_msg(int fd, SSL *ssl, uint32_t gen, const char *json_str) {
    cJSON *root = cJSON_Parse(json_str);
    if (!root) return;
    const cJSON *t = cJSON_GetObjectItemCaseSensitive(root, "t");
    if (!cJSON_IsString(t) || !t->valuestring) { cJSON_Delete(root); return; }

    int send_beacon = 0;
    uint8_t beacon_copy[80];
    uint32_t beacon_len = 0;
    char my_fc_copy[16] = "";
    char my_name_copy[32] = "";
    int friends_only_copy = 0;

    pthread_mutex_lock(&g_mu);
    if (gen != g_gen) {
        pthread_mutex_unlock(&g_mu);
        cJSON_Delete(root);
        return;
    }
    if (strcmp(t->valuestring, "rooms") == 0) {
        const cJSON *rooms = cJSON_GetObjectItemCaseSensitive(root, "rooms");
        if (g_role == 4) {
            int cnt = 0;
            if (cJSON_IsArray(rooms)) {
                int n = cJSON_GetArraySize(rooms);
                if (n > PSZ_WS_MAX_ROOMS) n = PSZ_WS_MAX_ROOMS;
                for (int i = 0; i < n; i++) {
                    const cJSON *r = cJSON_GetArrayItem(rooms, i);
                    const cJSON *id = cJSON_GetObjectItemCaseSensitive(r, "id");
                    const cJSON *bc = cJSON_GetObjectItemCaseSensitive(r, "beacon");
                    if (!cJSON_IsString(id) || !cJSON_IsString(bc)) continue;
                    PszWsRoomMeta *rm = &g_friend_rooms[cnt];
                    memset(rm, 0, sizeof(*rm));
                    snprintf(rm->id, sizeof(rm->id), "%s", id->valuestring);
                    const cJSON *hc = cJSON_GetObjectItemCaseSensitive(r, "hostCode");
                    const cJSON *hn = cJSON_GetObjectItemCaseSensitive(r, "hostName");
                    const cJSON *pl = cJSON_GetObjectItemCaseSensitive(r, "players");
                    const cJSON *fo = cJSON_GetObjectItemCaseSensitive(r, "friendsOnly");
                    if (cJSON_IsString(hc) && hc->valuestring) snprintf(rm->host_code, sizeof(rm->host_code), "%s", hc->valuestring);
                    if (cJSON_IsString(hn) && hn->valuestring) snprintf(rm->host_name, sizeof(rm->host_name), "%s", hn->valuestring);
                    rm->players = cJSON_IsNumber(pl) ? pl->valueint : 1;
                    rm->friends_only = cJSON_IsTrue(fo) ? 1 : 0;
                    rm->is_friend = 1;
                    b64_decode(bc->valuestring, rm->beacon, 80);
                    cnt++;
                }
            }
            g_friend_room_count = cnt;
        } else {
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

                    PszWsRoomMeta *rm = &g_scanned_rooms[cnt];
                    memset(rm, 0, sizeof(*rm));
                    snprintf(rm->id, sizeof(rm->id), "%s", id->valuestring);
                    const cJSON *hc = cJSON_GetObjectItemCaseSensitive(r, "hostCode");
                    const cJSON *hn = cJSON_GetObjectItemCaseSensitive(r, "hostName");
                    const cJSON *pl = cJSON_GetObjectItemCaseSensitive(r, "players");
                    const cJSON *fo = cJSON_GetObjectItemCaseSensitive(r, "friendsOnly");
                    const cJSON *isf = cJSON_GetObjectItemCaseSensitive(r, "isFriend");
                    if (cJSON_IsString(hc) && hc->valuestring) snprintf(rm->host_code, sizeof(rm->host_code), "%s", hc->valuestring);
                    if (cJSON_IsString(hn) && hn->valuestring) snprintf(rm->host_name, sizeof(rm->host_name), "%s", hn->valuestring);
                    rm->players = cJSON_IsNumber(pl) ? pl->valueint : 1;
                    rm->friends_only = cJSON_IsTrue(fo) ? 1 : 0;
                    rm->is_friend = cJSON_IsTrue(isf) ? 1 : 0;
                    memcpy(rm->beacon, ev + 2 + cnt * 80, 80);
                    cnt++;
                }
            }
            g_room_count = cnt;
            g_scanned_room_count = cnt;
            ev[1] = (uint8_t)cnt;
            q_push_locked(ev, (uint32_t)(2 + cnt * 80));
        }
    } else if (strcmp(t->valuestring, "peers") == 0) {
        const cJSON *peers = cJSON_GetObjectItemCaseSensitive(root, "peers");
        int cnt = 0;
        if (cJSON_IsArray(peers)) {
            int n = cJSON_GetArraySize(peers);
            if (n > PSZ_WS_MAX_PEERS) n = PSZ_WS_MAX_PEERS;
            for (int i = 0; i < n; i++) {
                const cJSON *p = cJSON_GetArrayItem(peers, i);
                PszWsPeerMeta *pm = &g_room_peers[cnt];
                memset(pm, 0, sizeof(*pm));
                const cJSON *sl = cJSON_GetObjectItemCaseSensitive(p, "slot");
                const cJSON *fc = cJSON_GetObjectItemCaseSensitive(p, "fc");
                const cJSON *nm = cJSON_GetObjectItemCaseSensitive(p, "name");
                pm->slot = cJSON_IsNumber(sl) ? sl->valueint : 0;
                if (cJSON_IsString(fc) && fc->valuestring) snprintf(pm->fc, sizeof(pm->fc), "%s", fc->valuestring);
                if (cJSON_IsString(nm) && nm->valuestring) snprintf(pm->name, sizeof(pm->name), "%s", nm->valuestring);
                cnt++;
            }
        }
        g_room_peer_count = cnt;
    } else if (strcmp(t->valuestring, "hosted") == 0) {
        uint8_t ev[2] = { PSZ_WS_EV_HOSTED, 0 };
        q_push_locked(ev, 2);
        if (g_host_beacon_len > 0) {
            beacon_len = g_host_beacon_len > 80u ? 80u : g_host_beacon_len;
            memcpy(beacon_copy, g_host_beacon, beacon_len);
            snprintf(my_fc_copy, sizeof(my_fc_copy), "%s", g_my_fc);
            snprintf(my_name_copy, sizeof(my_name_copy), "%s", g_my_name);
            friends_only_copy = g_host_friends_only;
            send_beacon = 1;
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
    } else if (strcmp(t->valuestring, "host_left") == 0 || strcmp(t->valuestring, "error") == 0) {
        if (g_role != 4) {
            uint8_t ev[2] = { PSZ_WS_EV_DISCONNECTED, 1 };
            q_push_locked(ev, 2);
        }
    }
    pthread_mutex_unlock(&g_mu);
    cJSON_Delete(root);

    if (send_beacon) {
        char b64[160];
        b64_encode(beacon_copy, (int)beacon_len, b64);
        cJSON *obj = cJSON_CreateObject();
        cJSON_AddStringToObject(obj, "t", "beacon");
        cJSON_AddStringToObject(obj, "beacon", b64);
        cJSON_AddStringToObject(obj, "vis", friends_only_copy ? "friends" : "public");
        if (my_fc_copy[0]) cJSON_AddStringToObject(obj, "fc", my_fc_copy);
        if (my_name_copy[0]) cJSON_AddStringToObject(obj, "name", my_name_copy);
        char *json = cJSON_PrintUnformatted(obj);
        if (json) {
            ws_send_frame(fd, ssl, gen, 0x1, (const uint8_t *)json, strlen(json));
            cJSON_free(json);
        }
        cJSON_Delete(obj);
    }
}

static void *ws_thread_fn(void *arg) {
    WsConnCtx *ctx = (WsConnCtx *)arg;
    int fd = -1;
    SSL_CTX *ssl_ctx = NULL;
    SSL *ssl = NULL;

    int use_tls = 0;
    const char *p = ctx->base_url;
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

    char full_path[1792];
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, ctx->path_suffix);

    char port_str[16];
    snprintf(port_str, sizeof(port_str), "%d", port);
    struct addrinfo hints, *res = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (!gen_alive(ctx->gen)) goto fail;
    if (getaddrinfo(host, port_str, &hints, &res) != 0 || !res) goto fail;

    for (struct addrinfo *ai = res; ai; ai = ai->ai_next) {
        if (!gen_alive(ctx->gen)) break;
        fd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (fd < 0) continue;
        struct timeval tv; tv.tv_sec = 5; tv.tv_usec = 0;
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        int one = 1;
        setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
        if (connect(fd, ai->ai_addr, ai->ai_addrlen) == 0) break;
        close(fd);
        fd = -1;
    }
    freeaddrinfo(res);
    if (fd < 0 || !gen_alive(ctx->gen)) goto fail;

    if (use_tls) {
        ssl_ctx = SSL_CTX_new(TLS_client_method());
        if (!ssl_ctx) goto fail;
        SSL_CTX_set_default_verify_paths(ssl_ctx);
        ssl = SSL_new(ssl_ctx);
        if (!ssl) goto fail;
        SSL_set_tlsext_host_name(ssl, host);
        SSL_set_fd(ssl, fd);
        if (SSL_connect(ssl) != 1) goto fail;
    }

    if (!gen_alive(ctx->gen)) goto fail;

    /* Switch socket to non-blocking so poll() drives reads, writes, and instant disconnect wakeup. */
    {
        int fl = fcntl(fd, F_GETFL, 0);
        if (fl >= 0) fcntl(fd, F_SETFL, fl | O_NONBLOCK);
    }

    uint8_t key_raw[16];
    char key_b64[32];
    if (RAND_bytes(key_raw, 16) != 1) memset(key_raw, 0x42, sizeof(key_raw));
    b64_encode(key_raw, 16, key_b64);

    char req[2560];
    int rlen = snprintf(req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: %s\r\n"
        "Sec-WebSocket-Version: 13\r\n\r\n",
        full_path, host, key_b64);
    if (io_write_all(fd, ssl, ctx->gen, (const uint8_t *)req, (size_t)rlen) != 0) goto fail;

    char resp[2048];
    size_t rpos = 0;
    while (rpos + 1 < sizeof(resp)) {
        uint8_t ch = 0;
        if (io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 0, NULL, &ch, 1) != 0) goto fail;
        resp[rpos++] = (char)ch;
        resp[rpos] = '\0';
        if (rpos >= 4 && memcmp(resp + rpos - 4, "\r\n\r\n", 4) == 0) break;
    }
    if (!strstr(resp, " 101 ")) goto fail;

    time_t last_ping_ts = time(NULL);

    if (ctx->role == 2) {
        char b64[128];
        b64_encode(ctx->beacon, (int)(ctx->beacon_len ? ctx->beacon_len : 80u), b64);
        char hello[256];
        int h = snprintf(hello, sizeof(hello), "{\"t\":\"beacon\",\"beacon\":\"%s\"}", b64);
        if (h > 0 && h < (int)sizeof(hello)) {
            if (ws_send_frame(fd, ssl, ctx->gen, 0x1, (const uint8_t *)hello, (size_t)h) != 0) goto fail;
        }
    }

    uint8_t msg[WS_EV_MAX + 1];
    while (gen_alive(ctx->gen)) {
        uint8_t h2[2];
        if (io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 1, &last_ping_ts, h2, 2) != 0) break;
        uint8_t opcode = h2[0] & 0x0fu;
        int masked = (h2[1] & 0x80u) != 0;
        uint64_t plen = h2[1] & 0x7fu;
        if (plen == 126) {
            uint8_t e[2];
            if (io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 1, &last_ping_ts, e, 2) != 0) break;
            plen = ((uint64_t)e[0] << 8) | e[1];
        } else if (plen == 127) {
            uint8_t e[8];
            if (io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 1, &last_ping_ts, e, 8) != 0) break;
            plen = 0;
            for (int i = 0; i < 8; i++) plen = (plen << 8) | e[i];
        }
        uint8_t mkey[4] = {0, 0, 0, 0};
        if (masked && io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 1, &last_ping_ts, mkey, 4) != 0) break;

        if (plen <= WS_EV_MAX) {
            if (plen > 0 && io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 1, &last_ping_ts, msg, (size_t)plen) != 0) break;
            if (masked) {
                for (size_t i = 0; i < (size_t)plen; i++) msg[i] ^= mkey[i & 3u];
            }
            if (opcode == 0x1) {
                msg[plen] = '\0';
                handle_text_msg(fd, ssl, ctx->gen, (const char *)msg);
            } else if (opcode == 0x2) {
                uint8_t ev[WS_EV_MAX];
                if (plen >= 2 && plen + 3 <= WS_EV_MAX) {
                    uint16_t dlen = (uint16_t)(plen - 1);
                    ev[0] = PSZ_WS_EV_DATA;
                    ev[1] = msg[0];
                    ev[2] = (uint8_t)(dlen & 0xffu);
                    ev[3] = (uint8_t)((dlen >> 8) & 0xffu);
                    memcpy(ev + 4, msg + 1, (size_t)dlen);
                    pthread_mutex_lock(&g_mu);
                    if (ctx->gen == g_gen) q_push_locked(ev, (uint32_t)(4u + dlen));
                    pthread_mutex_unlock(&g_mu);
                }
            } else if (opcode == 0x8) {
                break;
            } else if (opcode == 0x9) {
                if (ws_send_frame(fd, ssl, ctx->gen, 0xA, msg, (size_t)plen) != 0) break;
            }
        } else {
            uint8_t drain[256];
            uint64_t rem = plen;
            while (rem > 0) {
                size_t chunk = rem > sizeof(drain) ? sizeof(drain) : (size_t)rem;
                if (io_read_exact(fd, ssl, ctx->wake_r, ctx->gen, ctx->role, 1, &last_ping_ts, drain, chunk) != 0) break;
                rem -= chunk;
            }
            if (rem > 0) break;
        }
    }

fail:
    if (ssl) { SSL_shutdown(ssl); SSL_free(ssl); }
    if (ssl_ctx) SSL_CTX_free(ssl_ctx);
    if (fd >= 0) close(fd);
    if (ctx->wake_r >= 0) close(ctx->wake_r);

    pthread_mutex_lock(&g_mu);
    if (ctx->gen == g_gen && g_role != 0) {
        if (g_role != 4) {
            uint8_t disc[2] = { PSZ_WS_EV_DISCONNECTED, 2 };
            q_push_locked(disc, 2);
        }
        g_role = 0;
        if (g_wake_w >= 0) { close(g_wake_w); g_wake_w = -1; }
    }
    pthread_mutex_unlock(&g_mu);
    free(ctx);
    return NULL;
}

static void disconnect_locked(void) {
    g_gen++;
    g_role = 0;
    g_q_head = g_q_tail = g_q_cnt = 0;
    g_tx_head = g_tx_tail = g_tx_cnt = 0;
    if (g_wake_w >= 0) {
        wake_worker_locked();
        close(g_wake_w);
        g_wake_w = -1;
    }
}

static int start_conn(const char *path_suffix, int role) {
    WsConnCtx *ctx = (WsConnCtx *)calloc(1, sizeof(WsConnCtx));
    if (!ctx) return -1;

    int pfds[2] = { -1, -1 };
    if (pipe(pfds) == 0) {
        int fl0 = fcntl(pfds[0], F_GETFL, 0);
        int fl1 = fcntl(pfds[1], F_GETFL, 0);
        if (fl0 >= 0) fcntl(pfds[0], F_SETFL, fl0 | O_NONBLOCK);
        if (fl1 >= 0) fcntl(pfds[1], F_SETFL, fl1 | O_NONBLOCK);
    }

    pthread_mutex_lock(&g_mu);
    disconnect_locked();
    g_role = role;
    if (role == 2 || role == 3) g_room_peer_count = 0;
    g_wake_w = pfds[1];
    ctx->gen = g_gen;
    ctx->role = role;
    ctx->wake_r = pfds[0];
    snprintf(ctx->base_url, sizeof(ctx->base_url), "%s", g_server_url);
    snprintf(ctx->path_suffix, sizeof(ctx->path_suffix), "%s", path_suffix);
    memcpy(ctx->beacon, g_host_beacon, sizeof(ctx->beacon));
    ctx->beacon_len = g_host_beacon_len;

    pthread_t thr;
    int rc = pthread_create(&thr, NULL, ws_thread_fn, ctx);
    if (rc == 0) {
        pthread_detach(thr);
    } else {
        g_role = 0;
        if (g_wake_w >= 0) { close(g_wake_w); g_wake_w = -1; }
        if (pfds[0] >= 0) close(pfds[0]);
        free(ctx);
    }
    pthread_mutex_unlock(&g_mu);
    return (rc == 0) ? 0 : -1;
}

void psz_ws_set_server(const char *base_url) {
    if (!base_url || !base_url[0]) return;
    pthread_mutex_lock(&g_mu);
    snprintf(g_server_url, sizeof(g_server_url), "%s", base_url);
    pthread_mutex_unlock(&g_mu);
}

const char *psz_ws_get_server(void) { return g_server_url; }

void psz_ws_set_identity(const char *fc12, const char *player_name) {
    pthread_mutex_lock(&g_mu);
    if (fc12) snprintf(g_my_fc, sizeof(g_my_fc), "%s", fc12);
    if (player_name) snprintf(g_my_name, sizeof(g_my_name), "%s", player_name);
    pthread_mutex_unlock(&g_mu);
}

void psz_ws_set_host_privacy(int friends_only) {
    pthread_mutex_lock(&g_mu);
    g_host_friends_only = friends_only ? 1 : 0;
    pthread_mutex_unlock(&g_mu);
}

void psz_ws_set_friends_csv(const char *csv_codes) {
    pthread_mutex_lock(&g_mu);
    snprintf(g_friends_csv, sizeof(g_friends_csv), "%s", csv_codes ? csv_codes : "");
    if (g_role == 1 || g_role == 4) {
        cJSON *obj = cJSON_CreateObject();
        cJSON_AddStringToObject(obj, "t", "scan");
        cJSON_AddStringToObject(obj, "friends", g_friends_csv);
        cJSON_AddStringToObject(obj, "mode", (g_role == 4) ? "friends" : "all");
        char *msg = cJSON_PrintUnformatted(obj);
        if (msg) {
            tx_push_locked(0x1, (const uint8_t *)msg, (uint32_t)strlen(msg));
            cJSON_free(msg);
        }
        cJSON_Delete(obj);
    }
    pthread_mutex_unlock(&g_mu);
}

void psz_ws_arm_direct_join(const char *room_id, const uint8_t *beacon80) {
    pthread_mutex_lock(&g_mu);
    if (room_id && room_id[0]) {
        g_direct_armed = 1;
        snprintf(g_direct_room_id, sizeof(g_direct_room_id), "%s", room_id);
        memset(g_direct_beacon, 0, sizeof(g_direct_beacon));
        if (beacon80) memcpy(g_direct_beacon, beacon80, 80);
    } else {
        g_direct_armed = 0;
        g_direct_room_id[0] = '\0';
    }
    pthread_mutex_unlock(&g_mu);
}

int psz_ws_host(const uint8_t *beacon, uint32_t beacon_len) {
    char path[512];
    char enc_name[128];
    pthread_mutex_lock(&g_mu);
    memset(g_host_beacon, 0, sizeof(g_host_beacon));
    if (beacon && beacon_len > 0) {
        g_host_beacon_len = beacon_len > 80u ? 80u : beacon_len;
        memcpy(g_host_beacon, beacon, g_host_beacon_len);
    } else {
        g_host_beacon_len = 80u;
    }
    ws_url_encode(g_my_name, enc_name, sizeof(enc_name));
    snprintf(path, sizeof(path), "/ws/host?vis=%s%s%s%s%s",
             g_host_friends_only ? "friends" : "public",
             g_my_fc[0] ? "&fc=" : "", g_my_fc,
             enc_name[0] ? "&name=" : "", enc_name);
    pthread_mutex_unlock(&g_mu);
    return start_conn(path, 2);
}

int psz_ws_scan(void) {
    pthread_mutex_lock(&g_mu);
    if (g_direct_armed && g_direct_room_id[0]) {
        disconnect_locked();
        g_direct_armed = 0;
        snprintf(g_room_ids[0], sizeof(g_room_ids[0]), "%s", g_direct_room_id);
        g_room_count = 1;
        g_scanned_room_count = 1;
        memset(&g_scanned_rooms[0], 0, sizeof(g_scanned_rooms[0]));
        snprintf(g_scanned_rooms[0].id, sizeof(g_scanned_rooms[0].id), "%s", g_direct_room_id);
        memcpy(g_scanned_rooms[0].beacon, g_direct_beacon, 80);
        g_scanned_rooms[0].is_friend = 1;
        uint8_t ev[2 + 80];
        ev[0] = PSZ_WS_EV_ROOMS;
        ev[1] = 1;
        memcpy(ev + 2, g_direct_beacon, 80);
        q_push_locked(ev, sizeof(ev));
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    char path[1280];
    if (g_friends_csv[0]) {
        snprintf(path, sizeof(path), "/ws/scan?mode=all&friends=%s", g_friends_csv);
    } else {
        snprintf(path, sizeof(path), "/ws/scan?mode=all");
    }
    g_scanned_room_count = 0;
    pthread_mutex_unlock(&g_mu);
    return start_conn(path, 1);
}

int psz_ws_scan_friends(void) {
    char path[1280];
    pthread_mutex_lock(&g_mu);
    g_friend_room_count = 0;
    if (g_friends_csv[0]) {
        snprintf(path, sizeof(path), "/ws/scan?mode=friends&friends=%s", g_friends_csv);
    } else {
        snprintf(path, sizeof(path), "/ws/scan?mode=friends");
    }
    pthread_mutex_unlock(&g_mu);
    return start_conn(path, 4);
}

void psz_ws_stop_friend_scan(void) {
    pthread_mutex_lock(&g_mu);
    if (g_role == 4) disconnect_locked();
    pthread_mutex_unlock(&g_mu);
}

int psz_ws_join(uint32_t room_idx) {
    char path[512];
    char enc_name[128];
    pthread_mutex_lock(&g_mu);
    if (room_idx >= (uint32_t)g_room_count || !g_room_ids[room_idx][0]) {
        pthread_mutex_unlock(&g_mu);
        return -1;
    }
    ws_url_encode(g_my_name, enc_name, sizeof(enc_name));
    snprintf(path, sizeof(path), "/ws/join/%s?fc=%s%s%s",
             g_room_ids[room_idx], g_my_fc,
             enc_name[0] ? "&name=" : "", enc_name);
    pthread_mutex_unlock(&g_mu);
    return start_conn(path, 3);
}

void psz_ws_disconnect(void) {
    pthread_mutex_lock(&g_mu);
    g_direct_armed = 0;
    disconnect_locked();
    pthread_mutex_unlock(&g_mu);
}

void psz_ws_set_entry(int allow) {
    const char *msg = allow ? "{\"t\":\"entry\",\"allow\":true}" : "{\"t\":\"entry\",\"allow\":false}";
    pthread_mutex_lock(&g_mu);
    if (g_role == 2) {
        tx_push_locked(0x1, (const uint8_t *)msg, (uint32_t)strlen(msg));
    }
    pthread_mutex_unlock(&g_mu);
}

int psz_ws_send_binary(const uint8_t *data, uint32_t len) {
    if (!data || len == 0 || len > WS_EV_MAX) return -1;
    pthread_mutex_lock(&g_mu);
    int rc = (g_role != 0) ? tx_push_locked(0x2, data, len) : -1;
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

int psz_ws_get_scanned_rooms(PszWsRoomMeta *out, int max_count) {
    if (!out || max_count <= 0) return 0;
    pthread_mutex_lock(&g_mu);
    int n = g_scanned_room_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_scanned_rooms, (size_t)n * sizeof(PszWsRoomMeta));
    pthread_mutex_unlock(&g_mu);
    return n;
}

int psz_ws_get_friend_rooms(PszWsRoomMeta *out, int max_count) {
    if (!out || max_count <= 0) return 0;
    pthread_mutex_lock(&g_mu);
    int n = g_friend_room_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_friend_rooms, (size_t)n * sizeof(PszWsRoomMeta));
    pthread_mutex_unlock(&g_mu);
    return n;
}

int psz_ws_get_room_peers(PszWsPeerMeta *out, int max_count) {
    if (!out || max_count <= 0) return 0;
    pthread_mutex_lock(&g_mu);
    int n = g_room_peer_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_room_peers, (size_t)n * sizeof(PszWsPeerMeta));
    pthread_mutex_unlock(&g_mu);
    return n;
}
