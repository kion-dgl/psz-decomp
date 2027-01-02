/* Phantasy Star Zero — Persistent Friend Code & Friend Roster Module
 *
 * Stores the player's 12-digit PSZ-style Friend Code (XXXX-XXXX-XXXX) and saved
 * friends in <data_dir>/friends.ini, plus live online hosting status and recent
 * party peer tracking for 1-click "Add as Friend" and "Join Friend's Party".
 *
 * Shared across macOS, Windows, and Linux desktop hosts.
 */
#ifndef PSZ_FRIENDS_H
#define PSZ_FRIENDS_H

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif

#include "psz_net_ws.h"

#define PSZ_MAX_FRIENDS 32

typedef struct {
    char code[16];          /* 12-digit normalized code, e.g. "365675827473" */
    char name[32];          /* Saved nickname (auto-updated when seen online) */
    /* Transient live status from relay friend scan */
    int     online;
    char    room_id[64];
    int     players;
    int     friends_only;
    uint8_t beacon[80];
} PszFriendEntry;

typedef struct {
    char path[1088];
    char my_code[16];       /* 12-digit normalized local Friend Code */
    PszFriendEntry entries[PSZ_MAX_FRIENDS];
    int  count;

    /* Recent/current party members (excluding self) for 1-click Add as Friend */
    PszWsPeerMeta recent_peers[PSZ_WS_MAX_PEERS];
    int  recent_peer_count;

    /* Lobby & Friend Roster interactive UI state */
    int  lobby_row;         /* GS 4 lstate==0: 0=Form Party, 1=Join Party, 2=Friend Roster */
    int  host_friends_only; /* 0=Public, 1=Friends Only */

    int  panel_open;        /* 0=closed, 1=Roster List, 2=Add by Code, 3=Remove Confirm */
    int  cursor;            /* Selected row inside Roster List */
    int  remove_idx;        /* Friend index pending removal confirmation */
    int  remove_confirm;    /* 0=No, 1=Yes */

    /* Add Friend by Code modal state */
    char input_digits[16];  /* 0..12 digits */
    int  input_len;
    int  pad_digit;         /* 0..9 digit picker for controller-only entry */
    char input_name[24];    /* Optional custom nickname */
    int  input_focus;       /* 0=code field, 1=name field */

    /* Toast feedback */
    char toast[96];
    int  toast_frames;
} PszFriendsState;

/* Normalize any string (with dashes/spaces) to 12 ASCII digits. Returns 1 if valid. */
static inline int psz_fc_normalize(const char *src, char out12[16]) {
    if (!src || !out12) return 0;
    int n = 0;
    for (const char *p = src; *p && n < 13; p++) {
        if (*p >= '0' && *p <= '9') {
            out12[n++] = *p;
        }
    }
    if (n != 12) {
        out12[0] = '\0';
        return 0;
    }
    out12[12] = '\0';
    return 1;
}

/* Format 12-digit code as "XXXX-XXXX-XXXX" (or "---- ---- ----" if empty). */
static inline void psz_fc_format(const char *code12, char out_fmt[20]) {
    char norm[16];
    if (!psz_fc_normalize(code12, norm)) {
        snprintf(out_fmt, 20, "---- ---- ----");
        return;
    }
    snprintf(out_fmt, 20, "%.4s-%.4s-%.4s", norm, norm + 4, norm + 8);
}

/* Format partial digit input (0..12 digits) as "1234-56__-____" for the Add modal. */
static inline void psz_fc_format_partial(const char *digits, int len, char out_fmt[20]) {
    char d[12];
    for (int i = 0; i < 12; i++) {
        d[i] = (i < len && digits[i] >= '0' && digits[i] <= '9') ? digits[i] : '_';
    }
    snprintf(out_fmt, 20, "%c%c%c%c-%c%c%c%c-%c%c%c%c",
             d[0], d[1], d[2], d[3],
             d[4], d[5], d[6], d[7],
             d[8], d[9], d[10], d[11]);
}

static inline void psz_friends_generate_code(char out12[16]) {
    uint64_t seed = (uint64_t)time(NULL) ^ ((uint64_t)(uintptr_t)out12 << 13);
#ifdef _WIN32
    seed ^= (uint64_t)_getpid() * 0x9e3779b97f4a7c15ULL;
#else
    seed ^= (uint64_t)getpid() * 0x9e3779b97f4a7c15ULL;
    FILE *ur = fopen("/dev/urandom", "rb");
    if (ur) {
        uint64_t r = 0;
        if (fread(&r, 1, sizeof(r), ur) == sizeof(r)) seed ^= r;
        fclose(ur);
    }
#endif
    /* SplitMix64 to generate 12 uniform decimal digits (avoiding leading 0000) */
    uint64_t z = seed + 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    z = z ^ (z >> 31);
    uint64_t v = (z % 900000000000ULL) + 100000000000ULL;
    snprintf(out12, 16, "%012llu", (unsigned long long)v);
}

static inline void psz_friends_set_toast(PszFriendsState *fs, const char *msg, int frames) {
    if (!fs) return;
    snprintf(fs->toast, sizeof(fs->toast), "%s", msg ? msg : "");
    fs->toast_frames = frames > 0 ? frames : 150;
}

static inline int psz_friends_find(const PszFriendsState *fs, const char *code_any) {
    char norm[16];
    if (!fs || !psz_fc_normalize(code_any, norm)) return -1;
    for (int i = 0; i < fs->count; i++) {
        if (strcmp(fs->entries[i].code, norm) == 0) return i;
    }
    return -1;
}

static inline void psz_friends_build_csv(const PszFriendsState *fs, char *out, size_t cap) {
    if (!out || cap == 0) return;
    out[0] = '\0';
    if (!fs || fs->count <= 0) return;
    size_t pos = 0;
    for (int i = 0; i < fs->count; i++) {
        if (!fs->entries[i].code[0]) continue;
        int n = snprintf(out + pos, cap - pos, "%s%s", (pos > 0 ? "," : ""), fs->entries[i].code);
        if (n < 0 || (size_t)n >= cap - pos) break;
        pos += (size_t)n;
    }
}

static inline void psz_friends_sync_ws_filter(const PszFriendsState *fs) {
    if (!fs) return;
    char csv[PSZ_MAX_FRIENDS * 14 + 8];
    psz_friends_build_csv(fs, csv, sizeof(csv));
    psz_ws_set_friends_csv(csv);
}

static inline void psz_friends_save(const PszFriendsState *fs) {
    if (!fs || !fs->path[0]) return;
    FILE *f = fopen(fs->path, "w");
    if (!f) return;
    char fmt[20];
    psz_fc_format(fs->my_code, fmt);
    fprintf(f, "# Phantasy Star Zero Friend Roster\n");
    fprintf(f, "my_code = %s\n", fmt);
    for (int i = 0; i < fs->count; i++) {
        psz_fc_format(fs->entries[i].code, fmt);
        fprintf(f, "friend = %s | %s\n", fmt, fs->entries[i].name[0] ? fs->entries[i].name : "Hunter");
    }
    fclose(f);
}

static inline void psz_friends_sanitize_label(const char *src, char *dst, size_t cap) {
    if (!dst || cap == 0) return;
    size_t o = 0;
    if (src) {
        while (*src && isspace((unsigned char)*src)) src++;
        for (; *src && o + 1 < cap; src++) {
            unsigned char c = (unsigned char)*src;
            if (c >= 32 && c <= 126 && c != '|' && c != '\r' && c != '\n') {
                dst[o++] = (char)c;
            }
        }
    }
    while (o > 0 && isspace((unsigned char)dst[o - 1])) o--;
    dst[o] = '\0';
}

static inline void psz_friends_load(PszFriendsState *fs, const char *data_dir) {
    if (!fs) return;
    memset(fs, 0, sizeof(*fs));
    if (data_dir && data_dir[0]) {
        snprintf(fs->path, sizeof(fs->path), "%s/friends.ini", data_dir);
    }
    int need_save = 0;
    FILE *f = fs->path[0] ? fopen(fs->path, "r") : NULL;
    if (f) {
        char line[256];
        while (fgets(line, sizeof(line), f)) {
            char *p = line;
            while (*p && isspace((unsigned char)*p)) p++;
            if (!*p || *p == '#' || *p == ';' || *p == '[') continue;
            char *eq = strchr(p, '=');
            if (!eq) continue;
            *eq = '\0';
            char *k = p;
            char *v = eq + 1;
            size_t kl = strlen(k);
            while (kl > 0 && isspace((unsigned char)k[kl - 1])) k[--kl] = '\0';
            while (*v && isspace((unsigned char)*v)) v++;
            size_t vl = strlen(v);
            while (vl > 0 && isspace((unsigned char)v[vl - 1])) v[--vl] = '\0';

            if (strcmp(k, "my_code") == 0) {
                psz_fc_normalize(v, fs->my_code);
            } else if (strcmp(k, "friend") == 0 && fs->count < PSZ_MAX_FRIENDS) {
                char *bar = strchr(v, '|');
                char name_buf[32] = "Hunter";
                if (bar) {
                    *bar = '\0';
                    psz_friends_sanitize_label(bar + 1, name_buf, sizeof(name_buf));
                    if (!name_buf[0]) snprintf(name_buf, sizeof(name_buf), "Hunter");
                }
                char norm[16];
                if (psz_fc_normalize(v, norm) && psz_friends_find(fs, norm) < 0) {
                    PszFriendEntry *e = &fs->entries[fs->count++];
                    memset(e, 0, sizeof(*e));
                    snprintf(e->code, sizeof(e->code), "%s", norm);
                    snprintf(e->name, sizeof(e->name), "%s", name_buf);
                }
            }
        }
        fclose(f);
    } else {
        need_save = 1;
    }

    if (!fs->my_code[0]) {
        psz_friends_generate_code(fs->my_code);
        need_save = 1;
    }
    if (need_save) {
        psz_friends_save(fs);
    }
    psz_friends_sync_ws_filter(fs);
}

/* Returns: 1=added, 0=already exists, -1=invalid code, -2=own code, -3=roster full */
static inline int psz_friends_add(PszFriendsState *fs, const char *code_any, const char *name_opt) {
    if (!fs) return -1;
    char norm[16];
    if (!psz_fc_normalize(code_any, norm)) return -1;
    if (strcmp(norm, fs->my_code) == 0) return -2;
    int existing = psz_friends_find(fs, norm);
    if (existing >= 0) {
        char clean[32];
        psz_friends_sanitize_label(name_opt, clean, sizeof(clean));
        if (clean[0] && (strcmp(fs->entries[existing].name, "Hunter") == 0 ||
                         strcmp(fs->entries[existing].name, "Friend") == 0)) {
            snprintf(fs->entries[existing].name, sizeof(fs->entries[existing].name), "%s", clean);
            psz_friends_save(fs);
        }
        return 0;
    }
    if (fs->count >= PSZ_MAX_FRIENDS) return -3;
    PszFriendEntry *e = &fs->entries[fs->count++];
    memset(e, 0, sizeof(*e));
    snprintf(e->code, sizeof(e->code), "%s", norm);
    char clean[32];
    psz_friends_sanitize_label(name_opt, clean, sizeof(clean));
    snprintf(e->name, sizeof(e->name), "%s", clean[0] ? clean : "Friend");
    psz_friends_save(fs);
    psz_friends_sync_ws_filter(fs);
    return 1;
}

static inline int psz_friends_remove(PszFriendsState *fs, int idx) {
    if (!fs || idx < 0 || idx >= fs->count) return 0;
    for (int i = idx; i + 1 < fs->count; i++) {
        fs->entries[i] = fs->entries[i + 1];
    }
    fs->count--;
    if (fs->count >= 0 && fs->count < PSZ_MAX_FRIENDS) {
        memset(&fs->entries[fs->count], 0, sizeof(fs->entries[fs->count]));
    }
    psz_friends_save(fs);
    psz_friends_sync_ws_filter(fs);
    return 1;
}

/* Refresh online status of saved friends from the relay friend-scan snapshot,
 * and auto-fill generic nicknames when a friend is seen hosting with a character name. */
static inline int psz_friends_refresh_online(PszFriendsState *fs) {
    if (!fs) return 0;
    PszWsRoomMeta rooms[PSZ_WS_MAX_ROOMS];
    int n = psz_ws_get_friend_rooms(rooms, PSZ_WS_MAX_ROOMS);
    int online_cnt = 0;
    int dirty_names = 0;

    for (int i = 0; i < fs->count; i++) {
        fs->entries[i].online = 0;
        fs->entries[i].room_id[0] = '\0';
        fs->entries[i].players = 0;
        fs->entries[i].friends_only = 0;
    }

    for (int r = 0; r < n; r++) {
        int idx = psz_friends_find(fs, rooms[r].host_code);
        if (idx < 0) continue;
        PszFriendEntry *e = &fs->entries[idx];
        e->online = 1;
        snprintf(e->room_id, sizeof(e->room_id), "%s", rooms[r].id);
        e->players = rooms[r].players > 0 ? rooms[r].players : 1;
        e->friends_only = rooms[r].friends_only;
        memcpy(e->beacon, rooms[r].beacon, sizeof(e->beacon));
        if (rooms[r].host_name[0] &&
            (strcmp(e->name, "Friend") == 0 || strcmp(e->name, "Hunter") == 0)) {
            char clean[32];
            psz_friends_sanitize_label(rooms[r].host_name, clean, sizeof(clean));
            if (clean[0]) {
                snprintf(e->name, sizeof(e->name), "%s", clean);
                dirty_names = 1;
            }
        }
        online_cnt++;
    }
    if (dirty_names) {
        psz_friends_save(fs);
    }
    return online_cnt;
}

/* Capture non-self peers from the current room into recent_peers[] so players can
 * 1-click "Add as Friend" during or after a party! */
static inline void psz_friends_capture_room_peers(PszFriendsState *fs) {
    if (!fs) return;
    PszWsPeerMeta cur[PSZ_WS_MAX_PEERS];
    int n = psz_ws_get_room_peers(cur, PSZ_WS_MAX_PEERS);
    for (int i = 0; i < n; i++) {
        char norm[16];
        if (!psz_fc_normalize(cur[i].fc, norm)) continue;
        if (strcmp(norm, fs->my_code) == 0) continue;
        int found = -1;
        for (int j = 0; j < fs->recent_peer_count; j++) {
            if (strcmp(fs->recent_peers[j].fc, norm) == 0) {
                found = j;
                break;
            }
        }
        if (found >= 0) {
            if (cur[i].name[0]) {
                snprintf(fs->recent_peers[found].name, sizeof(fs->recent_peers[found].name), "%s", cur[i].name);
            }
            fs->recent_peers[found].slot = cur[i].slot;
        } else {
            if (fs->recent_peer_count < PSZ_WS_MAX_PEERS) {
                PszWsPeerMeta *dst = &fs->recent_peers[fs->recent_peer_count++];
                dst->slot = cur[i].slot;
                snprintf(dst->fc, sizeof(dst->fc), "%s", norm);
                snprintf(dst->name, sizeof(dst->name), "%s", cur[i].name[0] ? cur[i].name : "Hunter");
            } else {
                /* Shift oldest out */
                for (int j = 0; j + 1 < PSZ_WS_MAX_PEERS; j++) fs->recent_peers[j] = fs->recent_peers[j + 1];
                PszWsPeerMeta *dst = &fs->recent_peers[PSZ_WS_MAX_PEERS - 1];
                dst->slot = cur[i].slot;
                snprintf(dst->fc, sizeof(dst->fc), "%s", norm);
                snprintf(dst->name, sizeof(dst->name), "%s", cur[i].name[0] ? cur[i].name : "Hunter");
            }
        }
    }
}

/* Return index into recent_peers[] of the first recent peer who isn't already a friend (-1 if none). */
static inline int psz_friends_first_unadded_peer(const PszFriendsState *fs) {
    if (!fs) return -1;
    for (int i = 0; i < fs->recent_peer_count; i++) {
        if (fs->recent_peers[i].fc[0] && psz_friends_find(fs, fs->recent_peers[i].fc) < 0) {
            return i;
        }
    }
    return -1;
}

#endif /* PSZ_FRIENDS_H */
