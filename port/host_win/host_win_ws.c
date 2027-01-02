/* Native Windows WebSocket client using WinHTTP (winhttp.dll — built into Windows 8/10/11).
 * Zero third-party dependencies; supports both ws:// (LAN/dev) and wss:// (Cloudflare Workers TLS).
 */
#define WIN32_LEAN_AND_MEAN
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#include <windows.h>
#include <winhttp.h>
#ifndef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
#define WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY WINHTTP_ACCESS_TYPE_DEFAULT_PROXY
#endif
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "psz_net_ws.h"
#include "cJSON.h"

#define WS_Q_CAP 128
#define WS_EV_MAX 1024

typedef struct {
    uint16_t len;
    uint8_t  data[WS_EV_MAX];
} WsEv;

static CRITICAL_SECTION g_lock;
static int g_lock_init = 0;
static HINTERNET g_hSession = NULL;
static HINTERNET g_hConnect = NULL;
static HINTERNET g_hWs = NULL;
static HANDLE g_thread = NULL;
static volatile LONG g_gen = 0;
static int g_role = 0;

static char g_server_url[512] = PSZ_DEFAULT_NET_SERVER;
static uint8_t g_host_beacon[80];
static uint32_t g_host_beacon_len = 0;
static char g_room_ids[4][64];
static int g_room_count = 0;

static char g_my_fc[16] = "";
static char g_my_name[32] = "";
static int  g_host_friends_only = 0;
static char g_friends_csv[1024] = "";

static PszWsRoomMeta g_scanned_rooms[PSZ_WS_MAX_ROOMS];
static int g_scanned_room_count = 0;
static PszWsRoomMeta g_friend_rooms[PSZ_WS_MAX_ROOMS];
static int g_friend_room_count = 0;
static PszWsPeerMeta g_room_peers[PSZ_WS_MAX_PEERS];
static int g_room_peer_count = 0;

static int     g_direct_armed = 0;
static char    g_direct_room_id[64] = "";
static uint8_t g_direct_beacon[80];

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

static WsEv g_q[WS_Q_CAP];
static int g_q_head = 0, g_q_tail = 0, g_q_count = 0;
static ULONGLONG g_last_ping_ms = 0;

static void ensure_init(void) {
    if (!g_lock_init) {
        InitializeCriticalSection(&g_lock);
        g_lock_init = 1;
    }
}

static void q_push_locked(const uint8_t *buf, uint32_t len) {
    if (len > WS_EV_MAX) len = WS_EV_MAX;
    if (g_q_count >= WS_Q_CAP) {
        g_q_head = (g_q_head + 1) % WS_Q_CAP;
        g_q_count--;
    }
    g_q[g_q_tail].len = (uint16_t)len;
    memcpy(g_q[g_q_tail].data, buf, len);
    g_q_tail = (g_q_tail + 1) % WS_Q_CAP;
    g_q_count++;
}

static const char k_b64_enc[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static void b64_encode(const uint8_t *in, size_t n, char *out) {
    size_t i = 0, o = 0;
    while (i < n) {
        uint32_t a = in[i++];
        uint32_t b = (i < n) ? in[i++] : 0;
        uint32_t c = (i < n) ? in[i++] : 0;
        uint32_t triple = (a << 16) | (b << 8) | c;
        size_t rem = n - (i - (i > n ? 0 : 0));
        (void)rem;
        out[o++] = k_b64_enc[(triple >> 18) & 63];
        out[o++] = k_b64_enc[(triple >> 12) & 63];
        out[o++] = k_b64_enc[(triple >> 6) & 63];
        out[o++] = k_b64_enc[triple & 63];
    }
    size_t mod = n % 3;
    if (mod == 1) { out[o - 2] = '='; out[o - 1] = '='; }
    else if (mod == 2) { out[o - 1] = '='; }
    out[o] = '\0';
}

static int b64_val(unsigned char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

static size_t b64_decode(const char *in, uint8_t *out, size_t max_out) {
    size_t o = 0;
    uint32_t val = 0;
    int bits = -8;
    for (const unsigned char *p = (const unsigned char *)in; *p; p++) {
        if (*p == '=') break;
        int d = b64_val(*p);
        if (d < 0) continue;
        val = (val << 6) | (uint32_t)d;
        bits += 6;
        if (bits >= 0) {
            if (o < max_out) out[o++] = (uint8_t)((val >> bits) & 0xffu);
            bits -= 8;
        }
    }
    return o;
}

static void ws_send_text_handle(HINTERNET ws, const char *txt) {
    if (!ws || !txt) return;
    WinHttpWebSocketSend(ws, WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE,
                         (PVOID)txt, (DWORD)strlen(txt));
}

static void handle_text_msg(HINTERNET ws, LONG gen, const char *txt) {
    cJSON *root = cJSON_Parse(txt);
    if (!root) return;
    cJSON *tj = cJSON_GetObjectItemCaseSensitive(root, "t");
    if (!cJSON_IsString(tj) || !tj->valuestring) {
        cJSON_Delete(root);
        return;
    }
    const char *t = tj->valuestring;

    EnterCriticalSection(&g_lock);
    if (gen != g_gen) {
        LeaveCriticalSection(&g_lock);
        cJSON_Delete(root);
        return;
    }

    if (strcmp(t, "rooms") == 0) {
        cJSON *arr = cJSON_GetObjectItemCaseSensitive(root, "rooms");
        cJSON *item = NULL;
        if (g_role == 4) {
            int cnt = 0;
            cJSON_ArrayForEach(item, arr) {
                if (cnt >= PSZ_WS_MAX_ROOMS) break;
                cJSON *rid = cJSON_GetObjectItemCaseSensitive(item, "id");
                cJSON *b64 = cJSON_GetObjectItemCaseSensitive(item, "beacon");
                if (!cJSON_IsString(rid) || !cJSON_IsString(b64)) continue;
                PszWsRoomMeta *rm = &g_friend_rooms[cnt];
                memset(rm, 0, sizeof(*rm));
                snprintf(rm->id, sizeof(rm->id), "%s", rid->valuestring);
                cJSON *hc = cJSON_GetObjectItemCaseSensitive(item, "hostCode");
                cJSON *hn = cJSON_GetObjectItemCaseSensitive(item, "hostName");
                cJSON *pl = cJSON_GetObjectItemCaseSensitive(item, "players");
                cJSON *fo = cJSON_GetObjectItemCaseSensitive(item, "friendsOnly");
                if (cJSON_IsString(hc) && hc->valuestring) snprintf(rm->host_code, sizeof(rm->host_code), "%s", hc->valuestring);
                if (cJSON_IsString(hn) && hn->valuestring) snprintf(rm->host_name, sizeof(rm->host_name), "%s", hn->valuestring);
                rm->players = cJSON_IsNumber(pl) ? pl->valueint : 1;
                rm->friends_only = cJSON_IsTrue(fo) ? 1 : 0;
                rm->is_friend = 1;
                b64_decode(b64->valuestring, rm->beacon, 80);
                cnt++;
            }
            g_friend_room_count = cnt;
        } else {
            uint8_t ev[2 + 4 * 80];
            memset(ev, 0, sizeof(ev));
            ev[0] = PSZ_WS_EV_ROOMS;
            int cnt = 0;
            cJSON_ArrayForEach(item, arr) {
                if (cnt >= 4) break;
                cJSON *rid = cJSON_GetObjectItemCaseSensitive(item, "id");
                cJSON *b64 = cJSON_GetObjectItemCaseSensitive(item, "beacon");
                if (!cJSON_IsString(rid) || !cJSON_IsString(b64)) continue;
                snprintf(g_room_ids[cnt], sizeof(g_room_ids[cnt]), "%s", rid->valuestring);
                b64_decode(b64->valuestring, ev + 2 + cnt * 80, 80);

                PszWsRoomMeta *rm = &g_scanned_rooms[cnt];
                memset(rm, 0, sizeof(*rm));
                snprintf(rm->id, sizeof(rm->id), "%s", rid->valuestring);
                cJSON *hc = cJSON_GetObjectItemCaseSensitive(item, "hostCode");
                cJSON *hn = cJSON_GetObjectItemCaseSensitive(item, "hostName");
                cJSON *pl = cJSON_GetObjectItemCaseSensitive(item, "players");
                cJSON *fo = cJSON_GetObjectItemCaseSensitive(item, "friendsOnly");
                cJSON *isf = cJSON_GetObjectItemCaseSensitive(item, "isFriend");
                if (cJSON_IsString(hc) && hc->valuestring) snprintf(rm->host_code, sizeof(rm->host_code), "%s", hc->valuestring);
                if (cJSON_IsString(hn) && hn->valuestring) snprintf(rm->host_name, sizeof(rm->host_name), "%s", hn->valuestring);
                rm->players = cJSON_IsNumber(pl) ? pl->valueint : 1;
                rm->friends_only = cJSON_IsTrue(fo) ? 1 : 0;
                rm->is_friend = cJSON_IsTrue(isf) ? 1 : 0;
                memcpy(rm->beacon, ev + 2 + cnt * 80, 80);
                cnt++;
            }
            g_room_count = cnt;
            g_scanned_room_count = cnt;
            ev[1] = (uint8_t)cnt;
            q_push_locked(ev, (uint32_t)(2 + cnt * 80));
        }
    } else if (strcmp(t, "peers") == 0) {
        cJSON *arr = cJSON_GetObjectItemCaseSensitive(root, "peers");
        cJSON *item = NULL;
        int cnt = 0;
        cJSON_ArrayForEach(item, arr) {
            if (cnt >= PSZ_WS_MAX_PEERS) break;
            PszWsPeerMeta *pm = &g_room_peers[cnt];
            memset(pm, 0, sizeof(*pm));
            cJSON *sl = cJSON_GetObjectItemCaseSensitive(item, "slot");
            cJSON *fc = cJSON_GetObjectItemCaseSensitive(item, "fc");
            cJSON *nm = cJSON_GetObjectItemCaseSensitive(item, "name");
            pm->slot = cJSON_IsNumber(sl) ? sl->valueint : 0;
            if (cJSON_IsString(fc) && fc->valuestring) snprintf(pm->fc, sizeof(pm->fc), "%s", fc->valuestring);
            if (cJSON_IsString(nm) && nm->valuestring) snprintf(pm->name, sizeof(pm->name), "%s", nm->valuestring);
            cnt++;
        }
        g_room_peer_count = cnt;
    } else if (strcmp(t, "hosted") == 0) {
        uint8_t ev[2] = { PSZ_WS_EV_HOSTED, 0 };
        q_push_locked(ev, 2);
        if (g_host_beacon_len > 0) {
            char b64[160];
            b64_encode(g_host_beacon, g_host_beacon_len, b64);
            cJSON *obj = cJSON_CreateObject();
            cJSON_AddStringToObject(obj, "t", "beacon");
            cJSON_AddStringToObject(obj, "beacon", b64);
            cJSON_AddStringToObject(obj, "vis", g_host_friends_only ? "friends" : "public");
            if (g_my_fc[0]) cJSON_AddStringToObject(obj, "fc", g_my_fc);
            if (g_my_name[0]) cJSON_AddStringToObject(obj, "name", g_my_name);
            char *msg = cJSON_PrintUnformatted(obj);
            if (msg) {
                ws_send_text_handle(ws, msg);
                cJSON_free(msg);
            }
            cJSON_Delete(obj);
        }
    } else if (strcmp(t, "joined") == 0) {
        cJSON *sj = cJSON_GetObjectItemCaseSensitive(root, "slot");
        uint8_t ev[2] = { PSZ_WS_EV_JOINED, (uint8_t)(cJSON_IsNumber(sj) ? sj->valueint : 0) };
        q_push_locked(ev, 2);
    } else if (strcmp(t, "peer_join") == 0) {
        cJSON *sj = cJSON_GetObjectItemCaseSensitive(root, "slot");
        uint8_t ev[2] = { PSZ_WS_EV_PEER_JOIN, (uint8_t)(cJSON_IsNumber(sj) ? sj->valueint : 0) };
        q_push_locked(ev, 2);
    } else if (strcmp(t, "peer_leave") == 0) {
        cJSON *sj = cJSON_GetObjectItemCaseSensitive(root, "slot");
        uint8_t ev[2] = { PSZ_WS_EV_PEER_LEAVE, (uint8_t)(cJSON_IsNumber(sj) ? sj->valueint : 0) };
        q_push_locked(ev, 2);
    } else if (strcmp(t, "host_left") == 0 || strcmp(t, "error") == 0) {
        if (g_role != 4) {
            uint8_t ev[2] = { PSZ_WS_EV_DISCONNECTED, 1 };
            q_push_locked(ev, 2);
        }
    }

    LeaveCriticalSection(&g_lock);
    cJSON_Delete(root);
}

typedef struct {
    int tls;
    INTERNET_PORT port;
    wchar_t whost[256];
    wchar_t wpath[1536];
    LONG gen;
} RecvArgs;

static DWORD WINAPI recv_thread_proc(LPVOID param) {
    RecvArgs *ra = (RecvArgs *)param;
    LONG gen = ra->gen;

    HINTERNET hSess = WinHttpOpen(L"psz-decomp/0.2", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                  WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    HINTERNET hConn = hSess ? WinHttpConnect(hSess, ra->whost, ra->port, 0) : NULL;
    HINTERNET hReq = hConn ? WinHttpOpenRequest(hConn, L"GET", ra->wpath, NULL, WINHTTP_NO_REFERER,
                                                WINHTTP_DEFAULT_ACCEPT_TYPES,
                                                ra->tls ? WINHTTP_FLAG_SECURE : 0) : NULL;
    free(ra);

    HINTERNET ws = NULL;
    if (hReq &&
        WinHttpSetOption(hReq, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET, NULL, 0) &&
        WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, NULL, 0, 0, 0) &&
        WinHttpReceiveResponse(hReq, NULL)) {
        ws = WinHttpWebSocketCompleteUpgrade(hReq, 0);
    }
    if (hReq) WinHttpCloseHandle(hReq);

    if (!ws) {
        if (hConn) WinHttpCloseHandle(hConn);
        if (hSess) WinHttpCloseHandle(hSess);
        EnterCriticalSection(&g_lock);
        if (gen == g_gen && g_role != 0) {
            if (g_role != 4) {
                uint8_t ev[2] = { PSZ_WS_EV_DISCONNECTED, 2 };
                q_push_locked(ev, 2);
            }
            g_role = 0;
        }
        LeaveCriticalSection(&g_lock);
        return 0;
    }

    EnterCriticalSection(&g_lock);
    if (gen != g_gen || g_role == 0) {
        LeaveCriticalSection(&g_lock);
        WinHttpWebSocketClose(ws, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, NULL, 0);
        WinHttpCloseHandle(ws);
        WinHttpCloseHandle(hConn);
        WinHttpCloseHandle(hSess);
        return 0;
    }
    g_hSession = hSess;
    g_hConnect = hConn;
    g_hWs = ws;
    LeaveCriticalSection(&g_lock);

    uint8_t msg_buf[16384];
    DWORD total = 0;

    for (;;) {
        WINHTTP_WEB_SOCKET_BUFFER_TYPE btype;
        DWORD got = 0;
        DWORD err = WinHttpWebSocketReceive(ws, msg_buf + total, (DWORD)(sizeof(msg_buf) - 1 - total), &got, &btype);
        if (err != ERROR_SUCCESS || btype == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) {
            break;
        }
        total += got;
        if (btype == WINHTTP_WEB_SOCKET_UTF8_FRAGMENT_BUFFER_TYPE ||
            btype == WINHTTP_WEB_SOCKET_BINARY_FRAGMENT_BUFFER_TYPE) {
            if (total >= sizeof(msg_buf) - 256) total = 0;
            continue;
        }
        if (btype == WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE) {
            msg_buf[total] = '\0';
            handle_text_msg(ws, gen, (const char *)msg_buf);
        } else if (btype == WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE) {
            if (total >= 2 && total <= 1020) {
                uint8_t ev[4 + 1020];
                uint16_t dlen = (uint16_t)(total - 1);
                ev[0] = PSZ_WS_EV_DATA;
                ev[1] = msg_buf[0];
                ev[2] = (uint8_t)(dlen & 0xffu);
                ev[3] = (uint8_t)(dlen >> 8);
                memcpy(ev + 4, msg_buf + 1, dlen);
                EnterCriticalSection(&g_lock);
                if (gen == g_gen) q_push_locked(ev, 4u + dlen);
                LeaveCriticalSection(&g_lock);
            }
        }
        total = 0;
    }

    EnterCriticalSection(&g_lock);
    if (gen == g_gen && g_role != 0) {
        if (g_role != 4) {
            uint8_t ev[2] = { PSZ_WS_EV_DISCONNECTED, 2 };
            q_push_locked(ev, 2);
        }
        g_role = 0;
    }
    LeaveCriticalSection(&g_lock);
    return 0;
}

static void disconnect_locked(void) {
    g_gen++;
    g_role = 0;
    if (g_hWs) {
        WinHttpWebSocketClose(g_hWs, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, NULL, 0);
        WinHttpCloseHandle(g_hWs);
        g_hWs = NULL;
    }
    if (g_hConnect) { WinHttpCloseHandle(g_hConnect); g_hConnect = NULL; }
    if (g_hSession) { WinHttpCloseHandle(g_hSession); g_hSession = NULL; }
    if (g_thread) { CloseHandle(g_thread); g_thread = NULL; }
    g_q_head = g_q_tail = g_q_count = 0;
}

static int parse_ws_url(const char *base, const char *path_suffix,
                        int *out_tls, wchar_t *out_host, size_t host_cap,
                        INTERNET_PORT *out_port, wchar_t *out_path, size_t path_cap) {
    int tls = 0;
    const char *p = base;
    if (_strnicmp(p, "wss://", 6) == 0) { tls = 1; p += 6; }
    else if (_strnicmp(p, "ws://", 5) == 0) { tls = 0; p += 5; }
    else if (_strnicmp(p, "https://", 8) == 0) { tls = 1; p += 8; }
    else if (_strnicmp(p, "http://", 7) == 0) { tls = 0; p += 7; }

    char host[256];
    char base_path[256] = "";
    const char *slash = strchr(p, '/');
    size_t hlen = slash ? (size_t)(slash - p) : strlen(p);
    if (hlen >= sizeof(host)) hlen = sizeof(host) - 1;
    memcpy(host, p, hlen);
    host[hlen] = '\0';
    if (slash) snprintf(base_path, sizeof(base_path), "%s", slash);
    size_t bplen = strlen(base_path);
    while (bplen > 0 && base_path[bplen - 1] == '/') base_path[--bplen] = '\0';

    INTERNET_PORT port = tls ? INTERNET_DEFAULT_HTTPS_PORT : INTERNET_DEFAULT_HTTP_PORT;
    char *colon = strchr(host, ':');
    if (colon) {
        *colon = '\0';
        int pt = atoi(colon + 1);
        if (pt > 0 && pt <= 65535) port = (INTERNET_PORT)pt;
    }

    char full_path[1536];
    snprintf(full_path, sizeof(full_path), "%s%s", base_path, path_suffix);

    *out_tls = tls;
    *out_port = port;
    MultiByteToWideChar(CP_UTF8, 0, host, -1, out_host, (int)host_cap);
    MultiByteToWideChar(CP_UTF8, 0, full_path, -1, out_path, (int)path_cap);
    return host[0] != '\0' ? 0 : -1;
}

static int connect_path(const char *path, int role) {
    ensure_init();
    RecvArgs *ra = (RecvArgs *)calloc(1, sizeof(RecvArgs));
    if (!ra) return -1;
    if (parse_ws_url(g_server_url, path, &ra->tls, ra->whost, 256, &ra->port, ra->wpath, 1536) != 0) {
        free(ra);
        return -1;
    }

    EnterCriticalSection(&g_lock);
    disconnect_locked();
    ra->gen = g_gen;
    g_role = role;
    if (role == 2 || role == 3) g_room_peer_count = 0;
    g_thread = CreateThread(NULL, 0, recv_thread_proc, ra, 0, NULL);
    int ok = (g_thread != NULL);
    if (!ok) {
        g_role = 0;
        free(ra);
    }
    LeaveCriticalSection(&g_lock);
    return ok ? 0 : -1;
}

void psz_ws_set_server(const char *base_url) {
    ensure_init();
    if (!base_url || !base_url[0]) return;
    EnterCriticalSection(&g_lock);
    snprintf(g_server_url, sizeof(g_server_url), "%s", base_url);
    LeaveCriticalSection(&g_lock);
}

const char *psz_ws_get_server(void) { return g_server_url; }

void psz_ws_set_identity(const char *fc12, const char *player_name) {
    ensure_init();
    EnterCriticalSection(&g_lock);
    if (fc12) snprintf(g_my_fc, sizeof(g_my_fc), "%s", fc12);
    if (player_name) snprintf(g_my_name, sizeof(g_my_name), "%s", player_name);
    LeaveCriticalSection(&g_lock);
}

void psz_ws_set_host_privacy(int friends_only) {
    ensure_init();
    EnterCriticalSection(&g_lock);
    g_host_friends_only = friends_only ? 1 : 0;
    LeaveCriticalSection(&g_lock);
}

void psz_ws_set_friends_csv(const char *csv_codes) {
    ensure_init();
    HINTERNET scan_ws = NULL;
    int scan_role = 0;
    char csv_copy[1024];
    EnterCriticalSection(&g_lock);
    snprintf(g_friends_csv, sizeof(g_friends_csv), "%s", csv_codes ? csv_codes : "");
    snprintf(csv_copy, sizeof(csv_copy), "%s", g_friends_csv);
    if (g_hWs && (g_role == 1 || g_role == 4)) {
        scan_ws = g_hWs;
        scan_role = g_role;
    }
    LeaveCriticalSection(&g_lock);
    if (scan_ws) {
        cJSON *obj = cJSON_CreateObject();
        cJSON_AddStringToObject(obj, "t", "scan");
        cJSON_AddStringToObject(obj, "friends", csv_copy);
        cJSON_AddStringToObject(obj, "mode", (scan_role == 4) ? "friends" : "all");
        char *msg = cJSON_PrintUnformatted(obj);
        if (msg) {
            ws_send_text_handle(scan_ws, msg);
            cJSON_free(msg);
        }
        cJSON_Delete(obj);
    }
}

void psz_ws_arm_direct_join(const char *room_id, const uint8_t *beacon80) {
    ensure_init();
    EnterCriticalSection(&g_lock);
    if (room_id && room_id[0]) {
        g_direct_armed = 1;
        snprintf(g_direct_room_id, sizeof(g_direct_room_id), "%s", room_id);
        memset(g_direct_beacon, 0, sizeof(g_direct_beacon));
        if (beacon80) memcpy(g_direct_beacon, beacon80, 80);
    } else {
        g_direct_armed = 0;
        g_direct_room_id[0] = '\0';
    }
    LeaveCriticalSection(&g_lock);
}

int psz_ws_host(const uint8_t *beacon, uint32_t beacon_len) {
    ensure_init();
    char path[512];
    char enc_name[128];
    EnterCriticalSection(&g_lock);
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
    LeaveCriticalSection(&g_lock);
    return connect_path(path, 2);
}

int psz_ws_scan(void) {
    ensure_init();
    EnterCriticalSection(&g_lock);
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
        LeaveCriticalSection(&g_lock);
        return 0;
    }
    char path[1280];
    if (g_friends_csv[0]) {
        snprintf(path, sizeof(path), "/ws/scan?mode=all&friends=%s", g_friends_csv);
    } else {
        snprintf(path, sizeof(path), "/ws/scan?mode=all");
    }
    g_scanned_room_count = 0;
    LeaveCriticalSection(&g_lock);
    return connect_path(path, 1);
}

int psz_ws_scan_friends(void) {
    ensure_init();
    char path[1280];
    EnterCriticalSection(&g_lock);
    g_friend_room_count = 0;
    if (g_friends_csv[0]) {
        snprintf(path, sizeof(path), "/ws/scan?mode=friends&friends=%s", g_friends_csv);
    } else {
        snprintf(path, sizeof(path), "/ws/scan?mode=friends");
    }
    LeaveCriticalSection(&g_lock);
    return connect_path(path, 4);
}

void psz_ws_stop_friend_scan(void) {
    ensure_init();
    EnterCriticalSection(&g_lock);
    if (g_role == 4) disconnect_locked();
    LeaveCriticalSection(&g_lock);
}

int psz_ws_join(uint32_t room_idx) {
    ensure_init();
    char path[512];
    char enc_name[128];
    EnterCriticalSection(&g_lock);
    if (room_idx >= (uint32_t)g_room_count || !g_room_ids[room_idx][0]) {
        LeaveCriticalSection(&g_lock);
        return -1;
    }
    ws_url_encode(g_my_name, enc_name, sizeof(enc_name));
    snprintf(path, sizeof(path), "/ws/join/%s?fc=%s%s%s",
             g_room_ids[room_idx], g_my_fc,
             enc_name[0] ? "&name=" : "", enc_name);
    LeaveCriticalSection(&g_lock);
    return connect_path(path, 3);
}

void psz_ws_disconnect(void) {
    ensure_init();
    EnterCriticalSection(&g_lock);
    g_direct_armed = 0;
    disconnect_locked();
    LeaveCriticalSection(&g_lock);
}

void psz_ws_set_entry(int allow) {
    ensure_init();
    EnterCriticalSection(&g_lock);
    HINTERNET ws = (g_role == 2) ? g_hWs : NULL;
    LeaveCriticalSection(&g_lock);
    if (ws) {
        ws_send_text_handle(ws, allow ? "{\"t\":\"entry\",\"allow\":true}" : "{\"t\":\"entry\",\"allow\":false}");
    }
}

int psz_ws_send_binary(const uint8_t *data, uint32_t len) {
    ensure_init();
    if (!data || len == 0) return -1;
    EnterCriticalSection(&g_lock);
    HINTERNET ws = g_hWs;
    LeaveCriticalSection(&g_lock);
    if (!ws) return -1;
    DWORD err = WinHttpWebSocketSend(ws, WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE, (PVOID)data, (DWORD)len);
    return (err == ERROR_SUCCESS) ? (int)len : -1;
}

int psz_ws_poll_event(uint8_t *out, uint32_t max_len) {
    ensure_init();
    if (!out || max_len == 0) return 0;

    ULONGLONG now_ms = GetTickCount64();
    HINTERNET ping_ws = NULL;
    EnterCriticalSection(&g_lock);
    if (g_hWs && g_role == 2 && (now_ms - g_last_ping_ms) >= 12000ULL) {
        g_last_ping_ms = now_ms;
        ping_ws = g_hWs;
    }
    if (g_q_count == 0) {
        LeaveCriticalSection(&g_lock);
        if (ping_ws) ws_send_text_handle(ping_ws, "{\"t\":\"ping\"}");
        return 0;
    }
    uint32_t n = g_q[g_q_head].len;
    if (n > max_len) n = max_len;
    memcpy(out, g_q[g_q_head].data, n);
    g_q_head = (g_q_head + 1) % WS_Q_CAP;
    g_q_count--;
    LeaveCriticalSection(&g_lock);
    if (ping_ws) ws_send_text_handle(ping_ws, "{\"t\":\"ping\"}");
    return (int)n;
}

int psz_ws_get_scanned_rooms(PszWsRoomMeta *out, int max_count) {
    ensure_init();
    if (!out || max_count <= 0) return 0;
    EnterCriticalSection(&g_lock);
    int n = g_scanned_room_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_scanned_rooms, (size_t)n * sizeof(PszWsRoomMeta));
    LeaveCriticalSection(&g_lock);
    return n;
}

int psz_ws_get_friend_rooms(PszWsRoomMeta *out, int max_count) {
    ensure_init();
    if (!out || max_count <= 0) return 0;
    EnterCriticalSection(&g_lock);
    int n = g_friend_room_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_friend_rooms, (size_t)n * sizeof(PszWsRoomMeta));
    LeaveCriticalSection(&g_lock);
    return n;
}

int psz_ws_get_room_peers(PszWsPeerMeta *out, int max_count) {
    ensure_init();
    if (!out || max_count <= 0) return 0;
    EnterCriticalSection(&g_lock);
    int n = g_room_peer_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_room_peers, (size_t)n * sizeof(PszWsPeerMeta));
    LeaveCriticalSection(&g_lock);
    return n;
}
