/* Native macOS WebSocket client using Apple Foundation NSURLSessionWebSocketTask.
 * Zero third-party dependencies; supports both ws:// (LAN/dev) and wss:// (Cloudflare Workers TLS).
 */
#import <Foundation/Foundation.h>
#include "psz_net_ws.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define WS_Q_CAP 128

static NSLock *g_lock = nil;
static NSURLSession *g_session = nil;
static NSURLSessionWebSocketTask *g_task = nil;
static uint64_t g_gen = 0;

static char g_server_url[512] = PSZ_DEFAULT_NET_SERVER;
static uint8_t g_host_beacon[80];
static uint32_t g_host_beacon_len = 0;
static char g_room_ids[4][64];
static int g_room_count = 0;
static int g_role = 0; /* 0=idle, 1=scan, 2=host, 3=client, 4=friend_scan */

/* Friend & Identity metadata */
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

/* One-shot direct friend join arming */
static int     g_direct_armed = 0;
static char    g_direct_room_id[64] = "";
static uint8_t g_direct_beacon[80];

static NSMutableArray<NSData *> *g_ev_queue = nil;
static CFAbsoluteTime g_last_ping_ts = 0.0;

static void ws_ensure_init(void) {
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        g_lock = [[NSLock alloc] init];
        g_ev_queue = [[NSMutableArray alloc] initWithCapacity:WS_Q_CAP];
        NSURLSessionConfiguration *cfg = [NSURLSessionConfiguration ephemeralSessionConfiguration];
        /* Long idle timeouts so lobby WebSockets never drop after 15s of inactivity (#74) */
        cfg.timeoutIntervalForRequest = 600.0;
        cfg.timeoutIntervalForResource = 0.0;
        g_session = [NSURLSession sessionWithConfiguration:cfg];
    });
}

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

static void ws_push_ev_locked(const uint8_t *buf, size_t len) {
    if (g_ev_queue.count >= WS_Q_CAP) {
        [g_ev_queue removeObjectAtIndex:0];
    }
    [g_ev_queue addObject:[NSData dataWithBytes:buf length:len]];
}

static void ws_send_json_task(NSURLSessionWebSocketTask *task, NSDictionary *dict) {
    if (!task) return;
    NSData *jsonData = [NSJSONSerialization dataWithJSONObject:dict options:0 error:nil];
    if (!jsonData) return;
    NSString *str = [[NSString alloc] initWithData:jsonData encoding:NSUTF8StringEncoding];
    if (!str) return;
    NSURLSessionWebSocketMessage *msg = [[NSURLSessionWebSocketMessage alloc] initWithString:str];
    [task sendMessage:msg completionHandler:^(NSError * _Nullable error) {
        (void)error;
    }];
}

static void ws_schedule_recv(NSURLSessionWebSocketTask *task, uint64_t gen);

static void ws_handle_text(NSURLSessionWebSocketTask *task, uint64_t gen, NSString *str) {
    NSData *d = [str dataUsingEncoding:NSUTF8StringEncoding];
    if (!d) return;
    id obj = [NSJSONSerialization JSONObjectWithData:d options:0 error:nil];
    if (![obj isKindOfClass:[NSDictionary class]]) return;
    NSDictionary *m = (NSDictionary *)obj;
    NSString *t = m[@"t"];
    if (![t isKindOfClass:[NSString class]]) return;

    [g_lock lock];
    if (gen != g_gen) {
        [g_lock unlock];
        return;
    }

    if ([t isEqualToString:@"rooms"]) {
        NSArray *rooms = m[@"rooms"];
        if (g_role == 4) {
            /* Friend Roster live scan: populate g_friend_rooms without disturbing ov013 */
            int cnt = 0;
            if ([rooms isKindOfClass:[NSArray class]]) {
                for (id item in rooms) {
                    if (cnt >= PSZ_WS_MAX_ROOMS) break;
                    if (![item isKindOfClass:[NSDictionary class]]) continue;
                    NSString *rid = item[@"id"];
                    NSString *b64 = item[@"beacon"];
                    if (![rid isKindOfClass:[NSString class]] || ![b64 isKindOfClass:[NSString class]]) continue;
                    NSData *bd = [[NSData alloc] initWithBase64EncodedString:b64 options:0];
                    if (!bd || bd.length == 0) continue;
                    PszWsRoomMeta *rm = &g_friend_rooms[cnt];
                    memset(rm, 0, sizeof(*rm));
                    snprintf(rm->id, sizeof(rm->id), "%s", rid.UTF8String);
                    NSString *hc = item[@"hostCode"];
                    NSString *hn = item[@"hostName"];
                    if ([hc isKindOfClass:[NSString class]]) snprintf(rm->host_code, sizeof(rm->host_code), "%s", hc.UTF8String);
                    if ([hn isKindOfClass:[NSString class]]) snprintf(rm->host_name, sizeof(rm->host_name), "%s", hn.UTF8String);
                    rm->players = [item[@"players"] intValue];
                    rm->friends_only = [item[@"friendsOnly"] boolValue] ? 1 : 0;
                    rm->is_friend = 1;
                    size_t cp = bd.length > 80 ? 80 : bd.length;
                    memcpy(rm->beacon, bd.bytes, cp);
                    cnt++;
                }
            }
            g_friend_room_count = cnt;
        } else {
            uint8_t ev[2 + 4 * 80];
            memset(ev, 0, sizeof(ev));
            ev[0] = PSZ_WS_EV_ROOMS;
            int cnt = 0;
            if ([rooms isKindOfClass:[NSArray class]]) {
                for (id item in rooms) {
                    if (cnt >= 4) break;
                    if (![item isKindOfClass:[NSDictionary class]]) continue;
                    NSString *rid = item[@"id"];
                    NSString *b64 = item[@"beacon"];
                    if (![rid isKindOfClass:[NSString class]] || ![b64 isKindOfClass:[NSString class]]) continue;
                    NSData *bd = [[NSData alloc] initWithBase64EncodedString:b64 options:0];
                    if (!bd || bd.length == 0) continue;
                    snprintf(g_room_ids[cnt], sizeof(g_room_ids[cnt]), "%s", rid.UTF8String);
                    size_t cp = bd.length > 80 ? 80 : bd.length;
                    memcpy(ev + 2 + cnt * 80, bd.bytes, cp);

                    PszWsRoomMeta *rm = &g_scanned_rooms[cnt];
                    memset(rm, 0, sizeof(*rm));
                    snprintf(rm->id, sizeof(rm->id), "%s", rid.UTF8String);
                    NSString *hc = item[@"hostCode"];
                    NSString *hn = item[@"hostName"];
                    if ([hc isKindOfClass:[NSString class]]) snprintf(rm->host_code, sizeof(rm->host_code), "%s", hc.UTF8String);
                    if ([hn isKindOfClass:[NSString class]]) snprintf(rm->host_name, sizeof(rm->host_name), "%s", hn.UTF8String);
                    rm->players = [item[@"players"] intValue];
                    rm->friends_only = [item[@"friendsOnly"] boolValue] ? 1 : 0;
                    rm->is_friend = [item[@"isFriend"] boolValue] ? 1 : 0;
                    memcpy(rm->beacon, bd.bytes, cp);
                    cnt++;
                }
            }
            g_room_count = cnt;
            g_scanned_room_count = cnt;
            ev[1] = (uint8_t)cnt;
            ws_push_ev_locked(ev, 2 + (size_t)cnt * 80);
        }
    } else if ([t isEqualToString:@"peers"]) {
        NSArray *peers = m[@"peers"];
        int cnt = 0;
        if ([peers isKindOfClass:[NSArray class]]) {
            for (id item in peers) {
                if (cnt >= PSZ_WS_MAX_PEERS) break;
                if (![item isKindOfClass:[NSDictionary class]]) continue;
                PszWsPeerMeta *pm = &g_room_peers[cnt];
                memset(pm, 0, sizeof(*pm));
                pm->slot = [item[@"slot"] intValue];
                NSString *fc = item[@"fc"];
                NSString *nm = item[@"name"];
                if ([fc isKindOfClass:[NSString class]]) snprintf(pm->fc, sizeof(pm->fc), "%s", fc.UTF8String);
                if ([nm isKindOfClass:[NSString class]]) snprintf(pm->name, sizeof(pm->name), "%s", nm.UTF8String);
                cnt++;
            }
        }
        g_room_peer_count = cnt;
    } else if ([t isEqualToString:@"hosted"]) {
        uint8_t ev[2] = { PSZ_WS_EV_HOSTED, 0 };
        ws_push_ev_locked(ev, 2);
        if (g_host_beacon_len > 0) {
            NSData *bd = [NSData dataWithBytes:g_host_beacon length:g_host_beacon_len];
            NSString *b64 = [bd base64EncodedStringWithOptions:0];
            NSMutableDictionary *payload = [NSMutableDictionary dictionaryWithDictionary:@{
                @"t": @"beacon",
                @"beacon": b64,
                @"vis": g_host_friends_only ? @"friends" : @"public",
            }];
            if (g_my_fc[0]) payload[@"fc"] = [NSString stringWithUTF8String:g_my_fc];
            if (g_my_name[0]) payload[@"name"] = [NSString stringWithUTF8String:g_my_name];
            ws_send_json_task(task, payload);
        }
    } else if ([t isEqualToString:@"joined"]) {
        int slot = [m[@"slot"] intValue];
        uint8_t ev[2] = { PSZ_WS_EV_JOINED, (uint8_t)(slot & 0xff) };
        ws_push_ev_locked(ev, 2);
    } else if ([t isEqualToString:@"peer_join"]) {
        int slot = [m[@"slot"] intValue];
        uint8_t ev[2] = { PSZ_WS_EV_PEER_JOIN, (uint8_t)(slot & 0xff) };
        ws_push_ev_locked(ev, 2);
    } else if ([t isEqualToString:@"peer_leave"]) {
        int slot = [m[@"slot"] intValue];
        uint8_t ev[2] = { PSZ_WS_EV_PEER_LEAVE, (uint8_t)(slot & 0xff) };
        ws_push_ev_locked(ev, 2);
    } else if ([t isEqualToString:@"host_left"] || [t isEqualToString:@"error"]) {
        if (g_role != 4) {
            uint8_t ev[2] = { PSZ_WS_EV_DISCONNECTED, 1 };
            ws_push_ev_locked(ev, 2);
        }
    }

    [g_lock unlock];
}

static void ws_schedule_recv(NSURLSessionWebSocketTask *task, uint64_t gen) {
    [task receiveMessageWithCompletionHandler:^(NSURLSessionWebSocketMessage * _Nullable message, NSError * _Nullable error) {
        if (error || !message) {
            [g_lock lock];
            int should_notify = (gen == g_gen && g_role != 0 && g_role != 4);
            if (gen == g_gen) {
                g_task = nil;
                g_role = 0;
            }
            if (should_notify) {
                uint8_t ev[2] = { PSZ_WS_EV_DISCONNECTED, 2 };
                ws_push_ev_locked(ev, 2);
            }
            [g_lock unlock];
            return;
        }

        if (message.type == NSURLSessionWebSocketMessageTypeString && message.string) {
            ws_handle_text(task, gen, message.string);
        } else if (message.type == NSURLSessionWebSocketMessageTypeData && message.data) {
            NSData *d = message.data;
            if (d.length >= 2 && d.length <= 1020) {
                const uint8_t *bytes = (const uint8_t *)d.bytes;
                uint8_t from_slot = bytes[0];
                uint16_t dlen = (uint16_t)(d.length - 1);
                uint8_t ev[4 + 1020];
                ev[0] = PSZ_WS_EV_DATA;
                ev[1] = from_slot;
                ev[2] = (uint8_t)(dlen & 0xffu);
                ev[3] = (uint8_t)(dlen >> 8);
                memcpy(ev + 4, bytes + 1, dlen);
                [g_lock lock];
                if (gen == g_gen) ws_push_ev_locked(ev, 4 + dlen);
                [g_lock unlock];
            }
        }

        ws_schedule_recv(task, gen);
    }];
}

static void ws_disconnect_locked(void) {
    g_gen++;
    if (g_task) {
        [g_task cancelWithCloseCode:NSURLSessionWebSocketCloseCodeNormalClosure reason:nil];
        g_task = nil;
    }
    g_role = 0;
    [g_ev_queue removeAllObjects];
}

static int ws_connect_path(const char *path, int role) {
    ws_ensure_init();
    char full[2048];
    size_t blen = strlen(g_server_url);
    while (blen > 0 && g_server_url[blen - 1] == '/') blen--;
    snprintf(full, sizeof(full), "%.*s%s", (int)blen, g_server_url, path);

    NSString *urlStr = [NSString stringWithUTF8String:full];
    NSURL *url = urlStr ? [NSURL URLWithString:urlStr] : nil;
    if (!url) return -1;

    [g_lock lock];
    ws_disconnect_locked();
    uint64_t gen = g_gen;
    g_role = role;
    if (role == 2 || role == 3) g_room_peer_count = 0;
    NSURLSessionWebSocketTask *task = [g_session webSocketTaskWithURL:url];
    g_task = task;
    [g_lock unlock];

    fprintf(stderr, "[net/ws] Connecting -> %s\n", full);
    [task resume];
    ws_schedule_recv(task, gen);
    return 0;
}

void psz_ws_set_server(const char *base_url) {
    ws_ensure_init();
    if (!base_url || !base_url[0]) return;
    [g_lock lock];
    snprintf(g_server_url, sizeof(g_server_url), "%s", base_url);
    [g_lock unlock];
}

const char *psz_ws_get_server(void) {
    return g_server_url;
}

void psz_ws_set_identity(const char *fc12, const char *player_name) {
    ws_ensure_init();
    [g_lock lock];
    if (fc12) snprintf(g_my_fc, sizeof(g_my_fc), "%s", fc12);
    if (player_name) snprintf(g_my_name, sizeof(g_my_name), "%s", player_name);
    [g_lock unlock];
}

void psz_ws_set_host_privacy(int friends_only) {
    ws_ensure_init();
    [g_lock lock];
    g_host_friends_only = friends_only ? 1 : 0;
    [g_lock unlock];
}

void psz_ws_set_friends_csv(const char *csv_codes) {
    ws_ensure_init();
    NSURLSessionWebSocketTask *scan_task = nil;
    int scan_role = 0;
    char csv_copy[1024];
    [g_lock lock];
    snprintf(g_friends_csv, sizeof(g_friends_csv), "%s", csv_codes ? csv_codes : "");
    snprintf(csv_copy, sizeof(csv_copy), "%s", g_friends_csv);
    if (g_task && (g_role == 1 || g_role == 4)) {
        scan_task = g_task;
        scan_role = g_role;
    }
    [g_lock unlock];
    if (scan_task) {
        ws_send_json_task(scan_task, @{
            @"t": @"scan",
            @"friends": [NSString stringWithUTF8String:csv_copy],
            @"mode": (scan_role == 4) ? @"friends" : @"all",
        });
    }
}

void psz_ws_arm_direct_join(const char *room_id, const uint8_t *beacon80) {
    ws_ensure_init();
    [g_lock lock];
    if (room_id && room_id[0]) {
        g_direct_armed = 1;
        snprintf(g_direct_room_id, sizeof(g_direct_room_id), "%s", room_id);
        memset(g_direct_beacon, 0, sizeof(g_direct_beacon));
        if (beacon80) memcpy(g_direct_beacon, beacon80, 80);
    } else {
        g_direct_armed = 0;
        g_direct_room_id[0] = '\0';
    }
    [g_lock unlock];
}

int psz_ws_host(const uint8_t *beacon, uint32_t beacon_len) {
    ws_ensure_init();
    char path[512];
    char enc_name[128];
    [g_lock lock];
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
    [g_lock unlock];
    return ws_connect_path(path, 2);
}

int psz_ws_scan(void) {
    ws_ensure_init();
    [g_lock lock];
    if (g_direct_armed && g_direct_room_id[0]) {
        /* One-shot direct friend join: synthesize 1-room scan result immediately for ov013 */
        ws_disconnect_locked();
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
        ws_push_ev_locked(ev, sizeof(ev));
        [g_lock unlock];
        return 0;
    }
    char path[1280];
    if (g_friends_csv[0]) {
        snprintf(path, sizeof(path), "/ws/scan?mode=all&friends=%s", g_friends_csv);
    } else {
        snprintf(path, sizeof(path), "/ws/scan?mode=all");
    }
    g_scanned_room_count = 0;
    [g_lock unlock];
    return ws_connect_path(path, 1);
}

int psz_ws_scan_friends(void) {
    ws_ensure_init();
    char path[1280];
    [g_lock lock];
    g_friend_room_count = 0;
    if (g_friends_csv[0]) {
        snprintf(path, sizeof(path), "/ws/scan?mode=friends&friends=%s", g_friends_csv);
    } else {
        snprintf(path, sizeof(path), "/ws/scan?mode=friends");
    }
    [g_lock unlock];
    return ws_connect_path(path, 4);
}

void psz_ws_stop_friend_scan(void) {
    ws_ensure_init();
    [g_lock lock];
    if (g_role == 4) {
        ws_disconnect_locked();
    }
    [g_lock unlock];
}

int psz_ws_join(uint32_t room_idx) {
    ws_ensure_init();
    char path[512];
    char enc_name[128];
    [g_lock lock];
    if (room_idx >= (uint32_t)g_room_count || !g_room_ids[room_idx][0]) {
        [g_lock unlock];
        return -1;
    }
    ws_url_encode(g_my_name, enc_name, sizeof(enc_name));
    snprintf(path, sizeof(path), "/ws/join/%s?fc=%s%s%s",
             g_room_ids[room_idx], g_my_fc,
             enc_name[0] ? "&name=" : "", enc_name);
    [g_lock unlock];
    return ws_connect_path(path, 3);
}

void psz_ws_disconnect(void) {
    ws_ensure_init();
    [g_lock lock];
    g_direct_armed = 0;
    ws_disconnect_locked();
    [g_lock unlock];
}

void psz_ws_set_entry(int allow) {
    ws_ensure_init();
    [g_lock lock];
    NSURLSessionWebSocketTask *task = (g_role == 2) ? g_task : nil;
    [g_lock unlock];
    if (task) {
        ws_send_json_task(task, @{ @"t": @"entry", @"allow": allow ? @YES : @NO });
    }
}

int psz_ws_send_binary(const uint8_t *data, uint32_t len) {
    ws_ensure_init();
    if (!data || len == 0) return -1;
    [g_lock lock];
    NSURLSessionWebSocketTask *task = g_task;
    [g_lock unlock];
    if (!task) return -1;
    NSData *payload = [NSData dataWithBytes:data length:len];
    NSURLSessionWebSocketMessage *msg = [[NSURLSessionWebSocketMessage alloc] initWithData:payload];
    [task sendMessage:msg completionHandler:^(NSError * _Nullable error) {
        (void)error;
    }];
    return (int)len;
}

int psz_ws_poll_event(uint8_t *out, uint32_t max_len) {
    ws_ensure_init();
    if (!out || max_len == 0) return 0;

    /* Periodic keepalive ping every 12s while connected so Cloudflare LobbyDO ROOM_TTL_MS (30s)
     * and NAT/proxy idle timers never drop hosted rooms or active sessions (#74). */
    CFAbsoluteTime now = CFAbsoluteTimeGetCurrent();
    NSURLSessionWebSocketTask *ping_task = nil;
    int ping_role = 0;
    [g_lock lock];
    if (g_task && (g_role == 2 || g_role == 3) && (now - g_last_ping_ts) >= 12.0) {
        g_last_ping_ts = now;
        ping_task = g_task;
        ping_role = g_role;
    }
    if (g_ev_queue.count == 0) {
        [g_lock unlock];
        if (ping_task) {
            if (ping_role == 2) ws_send_json_task(ping_task, @{ @"t": @"ping" });
            else [ping_task sendPingWithPongReceiveHandler:^(NSError * _Nullable e) { (void)e; }];
        }
        return 0;
    }
    NSData *d = g_ev_queue[0];
    [g_ev_queue removeObjectAtIndex:0];
    [g_lock unlock];
    if (ping_task) {
        if (ping_role == 2) ws_send_json_task(ping_task, @{ @"t": @"ping" });
        else [ping_task sendPingWithPongReceiveHandler:^(NSError * _Nullable e) { (void)e; }];
    }

    uint32_t n = (uint32_t)d.length;
    if (n > max_len) n = max_len;
    memcpy(out, d.bytes, n);
    return (int)n;
}

int psz_ws_get_scanned_rooms(PszWsRoomMeta *out, int max_count) {
    ws_ensure_init();
    if (!out || max_count <= 0) return 0;
    [g_lock lock];
    int n = g_scanned_room_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_scanned_rooms, (size_t)n * sizeof(PszWsRoomMeta));
    [g_lock unlock];
    return n;
}

int psz_ws_get_friend_rooms(PszWsRoomMeta *out, int max_count) {
    ws_ensure_init();
    if (!out || max_count <= 0) return 0;
    [g_lock lock];
    int n = g_friend_room_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_friend_rooms, (size_t)n * sizeof(PszWsRoomMeta));
    [g_lock unlock];
    return n;
}

int psz_ws_get_room_peers(PszWsPeerMeta *out, int max_count) {
    ws_ensure_init();
    if (!out || max_count <= 0) return 0;
    [g_lock lock];
    int n = g_room_peer_count;
    if (n > max_count) n = max_count;
    if (n > 0) memcpy(out, g_room_peers, (size_t)n * sizeof(PszWsPeerMeta));
    [g_lock unlock];
    return n;
}
