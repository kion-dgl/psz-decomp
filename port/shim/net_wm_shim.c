/* Clean-room Nintendo DS Mode 2 (Local Wireless / WH+WM) transport shim.
 *
 * Overrides the low-level NitroSDK WH wrapper (0x020bb0bc..0x020bbd78) and
 * bridges PSZ's real Multi-Play lobby (ov013) + Mode 2 transport (FUN_02074a48,
 * FUN_020bab7c, FUN_020bae44, FUN_020badc8, FUN_020bae04, FUN_02073c14) onto
 * the cross-platform WebSocket relay host API (psz_host_net_*).
 */
#include "port_host_api.h"

extern void *memcpy(void *dst, const void *src, unsigned long n);
extern void *memset(void *dst, int c, unsigned long n);

extern u8   *DAT_0211b2bc; /* Active Mode 2 transport object (created by FUN_020bab7c) */
extern u8    DAT_0211b3f0[]; /* DS Firmware Owner Nickname (10x UTF-16LE) */
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *mgr);
extern void  FUN_020bb054(void *transport); /* Broadcast cat=0 sub=1 peer-slot bitmap */
extern void  FUN_020bb03c(int status);      /* Send completion status callback */

/* 0x020c0788: Return DS Owner Nickname (UTF-16LE, 10 halfwords).
 * PSZ's Multi-Play party roster (FUN_020b3bc8) treats nick[0] == 0 as an EMPTY
 * party slot! Since the PC port runs without DS firmware NVRAM, lazily populate
 * DAT_0211b3f0 from the loaded character's name (or "Hunter" fallback). */
void *FUN_020c0788(void) {
    u16 *nick = (u16 *)DAT_0211b3f0;
    if (nick[0] == 0) {
        void *mgr = FUN_02086e3c();
        const u8 *save = mgr ? (const u8 *)FUN_020870c4(mgr) : (const u8 *)0;
        int i;
        memset(nick, 0, 20);
        if (save && *(const u16 *)(save + 2) != 0) {
            for (i = 0; i < 7; i++) {
                u16 ch = *(const u16 *)(save + 2 + i * 2);
                nick[i] = ch;
                if (ch == 0) break;
            }
        } else {
            static const u16 fallback[7] = { 'H', 'u', 'n', 't', 'e', 'r', 0 };
            for (i = 0; i < 7; i++) nick[i] = fallback[i];
        }
    }
    return (void *)DAT_0211b3f0;
}

typedef void (*WmRecvFn)(u32 aid, void *data, u32 size);

static const u8 *g_wm_cfg = (const u8 *)0;
static WmRecvFn  g_wm_recv_cb = (WmRecvFn)0;
static s32       g_wm_state = 0; /* 0=idle, 1=error, 2=busy/scanning, 3=host, 4=client */
static u16       g_wm_aid = 0;   /* 0=Host, 1..3=Client */
static s32       g_wm_room_count = 0;
static u8        g_wm_scan_bss[4][256]; /* ov013 reads 80-byte gameInfo at +80 */
static u8        g_wm_poll_buf[1024];

/* Pump queued host WebSocket events into PSZ's real Mode 2 state machine.
 * Called every VBlank from FUN_0200cc44(). */
void psz_net_wm_poll(void) {
    int guard;
    for (guard = 0; guard < 32; guard++) {
        s32 n = psz_host_net_poll((u32)(unsigned long)g_wm_poll_buf, (u32)sizeof(g_wm_poll_buf));
        if (n <= 0) break;
        u8 ev = g_wm_poll_buf[0];
        if (ev == PSZ_NET_EV_ROOMS) {
            int cnt = (int)g_wm_poll_buf[1];
            int i;
            if (cnt < 0) cnt = 0;
            if (cnt > 4) cnt = 4;
            g_wm_room_count = cnt;
            for (i = 0; i < cnt; i++) {
                memset(g_wm_scan_bss[i], 0, sizeof(g_wm_scan_bss[i]));
                /* Fill standard WMBssDesc sizes in case callers inspect them */
                *(u16 *)(g_wm_scan_bss[i] + 52) = 512u; /* parentMaxSize */
                *(u16 *)(g_wm_scan_bss[i] + 54) = 192u; /* childMaxSize */
                *(u16 *)(g_wm_scan_bss[i] + 76) = 80u;  /* userGameInfoLength */
                if (2 + (i + 1) * 80 <= n) {
                    memcpy(g_wm_scan_bss[i] + 80, g_wm_poll_buf + 2 + i * 80, 80);
                }
            }
        } else if (ev == PSZ_NET_EV_HOSTED) {
            g_wm_aid = 0;
            g_wm_state = 3;
            if (DAT_0211b2bc) {
                DAT_0211b2bc[12] = 1; /* Host slot 0 active */
            }
            psz_host_log((u32)(unsigned long)"[net/wm] Room hosted (slot 0)");
        } else if (ev == PSZ_NET_EV_JOINED) {
            u8 slot = g_wm_poll_buf[1];
            if (slot >= 1 && slot <= 3) {
                g_wm_aid = (u16)slot;
                g_wm_state = 4;
                if (DAT_0211b2bc) {
                    /* Mark Host slot 0 and local slot active immediately so ov013 never kicks
                     * Guest on a race before Host's first cat=0,sub=1 slot bitmap arrives (#74). */
                    DAT_0211b2bc[12] = 1;
                    DAT_0211b2bc[12 + slot] = 1;
                }
                psz_host_log_hex((u32)(unsigned long)"[net/wm] Joined room as slot", (u32)slot, 0);
            }
        } else if (ev == PSZ_NET_EV_PEER_JOIN) {
            u8 slot = g_wm_poll_buf[1];
            if (g_wm_state == 3 && slot >= 1 && slot <= 3 && DAT_0211b2bc) {
                DAT_0211b2bc[12] = 1;
                DAT_0211b2bc[12 + slot] = 1;
                FUN_020bb054(DAT_0211b2bc);
                psz_host_log_hex((u32)(unsigned long)"[net/wm] Peer joined slot", (u32)slot, 0);
            }
        } else if (ev == PSZ_NET_EV_PEER_LEAVE) {
            u8 slot = g_wm_poll_buf[1];
            if (g_wm_state == 3 && slot >= 1 && slot <= 3 && g_wm_recv_cb) {
                g_wm_recv_cb((u32)slot, (void *)0, 0u);
                psz_host_log_hex((u32)(unsigned long)"[net/wm] Peer left slot", (u32)slot, 0);
            }
        } else if (ev == PSZ_NET_EV_DATA) {
            if (n >= 4 && g_wm_recv_cb) {
                u8 from_slot = g_wm_poll_buf[1];
                u16 dlen = (u16)g_wm_poll_buf[2] | ((u16)g_wm_poll_buf[3] << 8);
                if (4 + (s32)dlen <= n && dlen > 0) {
                    if (g_wm_state == 3 && from_slot >= 1 && from_slot <= 3) {
                        g_wm_recv_cb((u32)from_slot, g_wm_poll_buf + 4, (u32)dlen);
                    } else if (g_wm_state == 4 && from_slot == 0) {
                        g_wm_recv_cb(0u, g_wm_poll_buf + 4, (u32)dlen);
                    }
                }
            }
        } else if (ev == PSZ_NET_EV_DISCONNECTED) {
            if (g_wm_state == 4 && g_wm_recv_cb) {
                g_wm_recv_cb(0u, (void *)0, 0u);
            }
            g_wm_state = 1;
            g_wm_room_count = 0;
            psz_host_log((u32)(unsigned long)"[net/wm] Disconnected from relay");
        }
    }
}

/* 0x020bb158: WH_Initialize(cfg, ...) */
void FUN_020bb158(void *cfg, int a1, int a2, int a3) {
    (void)a1; (void)a2; (void)a3;
    g_wm_cfg = (const u8 *)cfg;
    g_wm_state = 0;
    g_wm_aid = 0;
    g_wm_room_count = 0;
    memset(g_wm_scan_bss, 0, sizeof(g_wm_scan_bss));
    psz_host_log((u32)(unsigned long)"[net/wm] WH_Initialize");
}

/* 0x020bb37c: WH_SetReceiver(cb) */
void FUN_020bb37c(WmRecvFn cb) {
    g_wm_recv_cb = cb;
}

/* 0x020bb240: WH_StartHost() -> Form Party in ov013 */
void FUN_020bb240(void) {
    const u8 *beacon = (const u8 *)0;
    u32 beacon_len = 80u;
    if (g_wm_cfg) {
        beacon = *(const u8 *const *)(g_wm_cfg + 0);
        u16 cfg_len = *(const u16 *)(g_wm_cfg + 4);
        if (cfg_len > 0 && cfg_len <= 80u) beacon_len = cfg_len;
    }
    g_wm_aid = 0;
    g_wm_state = 2; /* connecting until PSZ_NET_EV_HOSTED */
    g_wm_room_count = 0;
    if (psz_host_net_host((u32)(unsigned long)beacon, beacon_len) < 0) {
        g_wm_state = 1;
    }
}

/* 0x020bb288: WH_StartScan() -> Join Party in ov013 */
void FUN_020bb288(void) {
    g_wm_aid = 0;
    g_wm_state = 2; /* scanning */
    g_wm_room_count = 0;
    if (psz_host_net_scan() < 0) {
        g_wm_state = 1;
    }
}

/* 0x020bb2d0: WH_Disconnect() */
void FUN_020bb2d0(void) {
    psz_host_net_disconnect();
    g_wm_state = 0;
    g_wm_aid = 0;
    g_wm_room_count = 0;
}

/* 0x020bbd78: WH_End() */
void FUN_020bbd78(void) {
    psz_host_net_disconnect();
    g_wm_state = 0;
    g_wm_aid = 0;
    g_wm_room_count = 0;
}

/* 0x020bb0bc: WH_GetFoundRoomCount() */
int FUN_020bb0bc(void) {
    psz_net_wm_poll();
    return g_wm_room_count;
}

/* 0x020bb0c8: WH_GetFoundRoom(index) -> returns WMBssDesc* with 80B gameInfo at +80 */
void *FUN_020bb0c8(int index) {
    if (g_wm_room_count >= 1 && index >= 0 && index < g_wm_room_count) {
        return g_wm_scan_bss[index];
    }
    return (void *)0;
}

/* 0x020bb0ec: WH_ConnectToRoom(index) */
int FUN_020bb0ec(int index) {
    if (index < 0 || index >= g_wm_room_count) return 0;
    g_wm_state = 2;
    if (psz_host_net_join((u32)index) < 0) {
        g_wm_state = 1;
        return 0;
    }
    return 1;
}

/* 0x020bb128: WH_RefreshScan() -> periodic room-list refresh during ov013 scan */
int FUN_020bb128(void) {
    psz_net_wm_poll();
    return 1;
}

/* 0x020bb30c: WH_GetState() (0=idle, 1=error, 2=busy, 3=host, 4=client) */
int FUN_020bb30c(void) {
    return g_wm_state;
}

/* 0x020bb318: WH_GetAid() (0=Host, 1..3=Client) */
int FUN_020bb318(void) {
    return (int)g_wm_aid;
}

/* 0x020bbca8: WH_IsSendReady() */
int FUN_020bbca8(void) {
    return (g_wm_state == 3 || g_wm_state == 4) ? 1 : 0;
}

/* 0x020bb324: WH_SendHostData(buf, size) */
int FUN_020bb324(void *buf, u32 size) {
    if (g_wm_state != 3 || !buf || size == 0 || size > 512u) return 0;
    s32 ok = psz_host_net_send((u32)(unsigned long)buf, size);
    FUN_020bb03c(ok >= 0 ? 1 : 0);
    return ok >= 0 ? 1 : 0;
}

/* 0x020bb34c: WH_SendClientData(buf, size) */
int FUN_020bb34c(void *buf, u32 size) {
    if (g_wm_state != 4 || !buf || size == 0 || size > 192u) return 0;
    s32 ok = psz_host_net_send((u32)(unsigned long)buf, size);
    FUN_020bb03c(ok >= 0 ? 1 : 0);
    return ok >= 0 ? 1 : 0;
}

/* 0x020bbc80: WM_SetEntry(allow) -> lock/unlock party in Lobby */
int FUN_020bbc80(void *arg) {
    psz_host_net_set_entry(arg != (void *)0 ? 1u : 0u);
    return 1;
}
