/* Native macOS port overrides for DS hardware-spinning NitroSDK functions.
 * These override the corresponding src/arm9/*.o objects ONLY in the macOS port
 * build (src/arm9/ remains 100% untouched and byte-matching for the DS ROM).
 */
#include "port_host_api.h"

extern void *memset(void *dst, int c, unsigned long n);

/* ---- OS Arena (14 MiB contiguous RAM inside 128 MiB linear memory, above static module arenas) ---- */
static u32 g_arena_lo = 0x01000000u;
static u32 g_arena_hi = 0x01e00000u;

u32 FUN_02067650(int id) { (void)id; return g_arena_lo; } /* OS_GetArenaLo */
u32 FUN_0206763c(int id) { (void)id; return g_arena_hi; } /* OS_GetArenaHi */
void FUN_02067664(int id, u32 lo) { (void)id; g_arena_lo = lo; } /* OS_SetArenaLo */
void FUN_02067678(int id, u32 hi) { (void)id; g_arena_hi = hi; } /* OS_SetArenaHi */

/* ---- OS Init / Tick / VBlank / Alarm / PXI (skip ARM7 hardware spinloops) ---- */
void FUN_02067484(void) {
    psz_host_log((u32)(unsigned long)"[shim] OS_Init");
}
void FUN_02067d1c(void) {
    psz_host_log((u32)(unsigned long)"[shim] OS_InitTick");
}
void FUN_02056a88(void) {
    psz_host_log((u32)(unsigned long)"[shim] CARD_Init");
}
void FUN_02068a60(void) {
    psz_host_log((u32)(unsigned long)"[shim] OS_InitAlarm");
}
void FUN_02067f48(void) {
    psz_host_log((u32)(unsigned long)"[shim] OS_InitVAlarm");
}
extern int FUN_020596e4(void *node, const char *name, int len);
static u32 g_rom_fs_archive[32];
static int g_fs_inited = 0;

u32 FUN_02055bcc(u32 dma_ch) {
    psz_host_log_hex((u32)(unsigned long)"[shim] FS_Init", dma_ch, 0);
    if (!g_fs_inited) {
        g_fs_inited = 1;
        memset(g_rom_fs_archive, 0, sizeof(g_rom_fs_archive));
        /* Register permanent "rom" sentinel at DAT_02112510.head so FS_ReleaseArchiveName
         * (FUN_02059798) never leaves head dangling after temporary NARC archives unmount. */
        FUN_020596e4(g_rom_fs_archive, "rom", 3);
    }
    return 1;
}

u64 FUN_02067e0c(void) {
    u32 lo = psz_host_get_ticks_lo();
    u32 hi = psz_host_get_ticks_hi();
    return ((u64)hi << 32) | (u64)lo;
}

/* NitroSDK RTC_GetTime (0x02068be8), RTC_GetDate (0x02068b3c), & RTC_GetDateTime (0x02068c9c):
 * Reads real host local date/time written by psz_ds_update_entropy() into SysWork 0x027ffd40..0x027ffd47,
 * falling back to monotonic host DS ticks (523,656 Hz) when running without wall-clock injection (#77). */
static void psz_rtc_fill_date(u32 *d) {
    const volatile u8 *rtc = (const volatile u8 *)0x027ffd40u;
    if (rtc[7] == 0x5Au && rtc[1] >= 1u && rtc[1] <= 12u && rtc[2] >= 1u && rtc[2] <= 31u) {
        d[0] = (u32)rtc[0];
        d[1] = (u32)rtc[1];
        d[2] = (u32)rtc[2];
        d[3] = (u32)(rtc[3] % 7u);
    } else {
        u64 secs = FUN_02067e0c() / 523656ULL;
        u32 day_off = (u32)(secs / 86400ULL);
        d[0] = 26u;
        d[1] = 1u;
        d[2] = 1u + (day_off % 27u);
        d[3] = day_off % 7u;
    }
}

static void psz_rtc_fill_time(u32 *t) {
    const volatile u8 *rtc = (const volatile u8 *)0x027ffd40u;
    if (rtc[7] == 0x5Au && rtc[4] < 24u && rtc[5] < 60u && rtc[6] < 60u) {
        t[0] = (u32)rtc[4];
        t[1] = (u32)rtc[5];
        t[2] = (u32)rtc[6];
    } else {
        u64 secs = FUN_02067e0c() / 523656ULL;
        u32 rem = (u32)(secs % 86400ULL);
        t[0] = rem / 3600u;
        t[1] = (rem % 3600u) / 60u;
        t[2] = rem % 60u;
    }
}

int FUN_02068be8(void *out_time) {
    if (out_time) psz_rtc_fill_time((u32 *)out_time);
    return 0;
}

int FUN_02068b3c(void *out_date) {
    if (out_date) psz_rtc_fill_date((u32 *)out_date);
    return 0;
}

int FUN_02068c9c(void *out_date, void *out_time) {
    if (out_date) psz_rtc_fill_date((u32 *)out_date);
    if (out_time) psz_rtc_fill_time((u32 *)out_time);
    return 0;
}

/* Override 0x0200d064 (Playtime millisecond accumulator):
 * Keeps prev_ticks & fractional remainder in static storage to eliminate both the wasm32
 * 8-byte alignment overlap at DAT_02101dd4+0x18 (which collided with FUN_0200d058) and
 * per-frame integer truncation loss at 60 FPS / uncapped refresh rates (#77). */
extern int FUN_02084bf8(void *);
extern u8  DAT_0211a51c[];
extern volatile u32 DAT_02101dd4[];

static u64 g_playtime_prev_ticks = 0ULL;
static u64 g_playtime_tick_rem   = 0ULL;
static int g_playtime_inited     = 0;

void FUN_0200d064(void) {
    u64 now = FUN_02067e0c();
    if (!g_playtime_inited) {
        g_playtime_prev_ticks = now;
        g_playtime_tick_rem   = 0ULL;
        g_playtime_inited     = 1;
        return;
    }
    u64 dt = (now >= g_playtime_prev_ticks) ? (now - g_playtime_prev_ticks) : 0ULL;
    g_playtime_prev_ticks = now;
    if (DAT_02101dd4[2] / 1000u <= 0x0036ee44u) {
        if (FUN_02084bf8(DAT_0211a51c) != 0 || DAT_02101dd4[4] == 0u) {
            u64 scaled = (dt << 6) + g_playtime_tick_rem;
            u32 dms = (u32)(scaled / 33514ULL);
            g_playtime_tick_rem = scaled % 33514ULL;
            DAT_02101dd4[2] += dms;
        }
    }
}

extern void FUN_020bafe8(void);
extern void FUN_0202057c(void);

#define PSZ_CARD_CB_Q_CAP 16
static void (*g_pending_card_cb_q[PSZ_CARD_CB_Q_CAP])(u32);
static u32    g_pending_card_arg_q[PSZ_CARD_CB_Q_CAP];
static int    g_pending_card_head = 0;
static int    g_pending_card_tail = 0;
static int    g_pending_card_cnt  = 0;

static void flush_pending_card_cb(void) {
    /* Drain queued async CARD completion callbacks in FIFO order so overlapping
     * save ops never overwrite/drop a callback and deadlock FUN_0200d1d4 (#100). */
    while (g_pending_card_cnt > 0) {
        void (*cb)(u32) = g_pending_card_cb_q[g_pending_card_head];
        u32 arg = g_pending_card_arg_q[g_pending_card_head];
        g_pending_card_head = (g_pending_card_head + 1) % PSZ_CARD_CB_Q_CAP;
        g_pending_card_cnt--;
        if (cb) cb(arg);
    }
}

extern void psz_net_wm_poll(void);
static void psz_font_sync_mode(void);

void FUN_0200cc44(void) { /* Real VBlank IRQ handler (0x0200cc44) */
    flush_pending_card_cb();
    psz_net_wm_poll();
    psz_font_sync_mode();
    FUN_020bafe8();
    FUN_0202057c();
    DAT_02101dd4[1] += 1u;
    *(volatile u32 *)0x027e3ff8u |= 1u;
}

void FUN_02068450(void) { /* SVC_WaitVBlankIntr */
    FUN_0200cc44();
    psz_host_vblank_wait();
}

/* ---- Lid sleep check: always open on macOS ---- */
int FUN_0200cee8(void) { return 0; }

/* ---- Instant Overlay Slot Loader (all 32 overlays are statically linked!) ---- */
struct OverlaySlotShim {
    u8 pad[0x78];
    s32 busy;
};

extern void psz_port_run_overlay_ctors(u32 ov_id);

int FUN_020c34d8(struct OverlaySlotShim *slot, int ov_id) {
    psz_host_log_hex((u32)(unsigned long)"[shim] OverlaySlot_RequestLoad", (u32)ov_id, 0);
    psz_host_overlay_load((u32)ov_id);
    if (ov_id >= 0 && ov_id < 32) {
        psz_port_run_overlay_ctors((u32)ov_id);
    }
    if (slot) slot->busy = 0;
    return 1;
}

void FUN_020c34c8(struct OverlaySlotShim *slot) {
    if (slot) slot->busy = 0;
}

/* ---- Touch Panel (native macOS mouse on bottom screen) ---- */
extern u8  g_arm9_mem[];
extern u16 DAT_020fc964;
extern int FUN_020bc2ac(int *rect);

struct PsZTouchState {
    int release;  /* +0x00 */
    int hold;     /* +0x04 */
    int repeat;   /* +0x08 */
    int trigger;  /* +0x0c */
    u16 x;        /* +0x10 */
    u16 y;        /* +0x12 */
    u16 touch;    /* +0x14 */
    u16 valid;    /* +0x16 */
};

#define PSZ_TP_STATE ((struct PsZTouchState *)(g_arm9_mem + (0x0211b360u - 0x02000000u)))

void FUN_020bc0bc(void) {
    struct PsZTouchState *st = PSZ_TP_STATE;
    st->release = 0;
    st->hold = 0;
    st->repeat = 0;
    st->trigger = 0;
    st->x = 0;
    st->y = 0;
    st->touch = 0;
    st->valid = 0;
    DAT_020fc964 = 0x14;
    psz_host_log((u32)(unsigned long)"[shim] TP_Init");
}

void FUN_020bc150(void) {
    struct PsZTouchState *st = PSZ_TP_STATE;
    u16 tp[4]; /* x, y, touch, valid (0 = TP_VALIDITY_VALID) */
    psz_host_touch_read((u32)(unsigned long)tp);
    if (tp[2] == 0 || tp[3] == 0) {
        st->x = tp[0];
        st->y = tp[1];
        st->touch = tp[2];
        st->valid = tp[3];
    }
    {
        u16 cur = st->touch;
        int prev = st->hold;
        st->trigger = (cur != 0 && prev == 0) ? 1 : 0;
        st->release = (cur == 0 && prev != 0) ? 1 : 0;
        st->hold = (int)cur;
        st->repeat = st->trigger;
        if (cur != 0) {
            DAT_020fc964--;
        } else {
            DAT_020fc964 = 0x14;
        }
        if (DAT_020fc964 == 0) {
            st->repeat = 1;
            DAT_020fc964 = 4;
        }
    }
}

/* 0x020bc238: Touch released this frame */
int FUN_020bc238(void) {
    return PSZ_TP_STATE->release;
}

/* 0x020bc294: Touch currently held inside rect */
int FUN_020bc294(int *rect) {
    if (!PSZ_TP_STATE->hold) return 0;
    return FUN_020bc2ac(rect);
}

/* ---- Sound / ARM7 PXI init stubs (avoid waiting on ARM7 FIFO!) ---- */
void FUN_0205a45c(u32 mask) { (void)mask; } /* SND / GX IRQ wait */
void FUN_02066c68(u32 ms) { (void)ms; } /* OS_Sleep: frame pacing is handled by host SDL VSync */

/* ---- NitroFS File I/O -> native macOS host ROM + NitroSDK mounted NARC archives ---- */
struct PsZFSFile {
    u32 pad0[8];     /* 0x00..0x1f; pad0[2] (0x08) = FSArchive* for mounted archives */
    s32 host_handle; /* 0x20 (or NitroSDK own_id when pad0[2] != 0) */
    u32 start;       /* 0x24 */
    u32 end;         /* 0x28 */
    u32 pos;         /* 0x2c */
    u32 pad1[6];     /* 0x30..0x47 */
};

struct PsZFsPair {
    u32 f0;
    u32 f4;
};

extern int FUN_02059ebc(struct PsZFsPair *, const void *);
extern int FUN_02059f44(void *, struct PsZFsPair);
extern int FUN_020594d4(void *, int);
extern void *memcpy(void *dst, const void *src, unsigned long n);

/* Ghidra-missed NitroSDK FS command table entries (DAT_020ed7d8[7], [8]) */
int FUN_0205910c(u32 *f) { /* FSi_OpenFileDirectCommand */
    f[9] = f[12];
    f[11] = f[12];
    f[10] = f[13];
    f[8] = f[14];
    return 0;
}

int FUN_02059134(void *f) { /* FSi_CloseFileCommand */
    (void)f;
    return 0;
}

static int is_mounted_archive_path(const char *path) {
    int i;
    for (i = 0; i <= 3 && path[i]; i++) {
        if (path[i] == '/' || path[i] == '\\') return 0;
        if (path[i] == ':') {
            if (i == 3 && (path[0] == 'r' || path[0] == 'R') &&
                          (path[1] == 'o' || path[1] == 'O') &&
                          (path[2] == 'm' || path[2] == 'M')) {
                return 0;
            }
            return 1;
        }
    }
    return 0;
}

void FUN_02059cd4(struct PsZFSFile *f) { /* FS_InitFile */
    if (f) memset(f, 0, sizeof(*f));
}

int FUN_02059fb4(struct PsZFSFile *f, const char *path) { /* FS_OpenFile */
    s32 h;
    if (!f || !path) return 0;
    if (is_mounted_archive_path(path)) {
        struct PsZFsPair fid;
        if (FUN_02059ebc(&fid, path) && FUN_02059f44(f, fid)) {
            return 1;
        }
        return 0;
    }
    h = psz_host_fs_open((u32)(unsigned long)path);
    if (h < 0) return 0;
    f->pad0[2] = 0;
    f->host_handle = h;
    f->start = 0;
    f->end = psz_host_fs_size(h);
    f->pos = 0;
    return 1;
}

int FUN_02059ffc(struct PsZFSFile *f) { /* FS_CloseFile */
    if (!f) return 0;
    if (f->pad0[2] != 0) {
        if (!FUN_020594d4(f, 8)) return 0;
        f->pad0[2] = 0;
        f->pad0[4] = 14;
        f->pad0[3] &= ~48u;
        return 1;
    }
    if (f->host_handle <= 0) return 0;
    psz_host_fs_close(f->host_handle);
    f->host_handle = 0;
    return 1;
}

int FUN_0205a150(struct PsZFSFile *f, void *dst, int len) { /* FS_ReadFile */
    s32 n;
    if (!f || !dst || len < 0) return -1;
    if (f->pad0[2] != 0) {
        u8 *arc = (u8 *)(unsigned long)f->pad0[2];
        const u8 *base = (const u8 *)(unsigned long)(*(u32 *)(arc + 40));
        u32 avail = (f->pos < f->end) ? (f->end - f->pos) : 0u;
        u32 to_read = ((u32)len < avail) ? (u32)len : avail;
        if (to_read > 0 && base) {
            memcpy(dst, base + f->pos, to_read);
            f->pos += to_read;
        }
        return (int)to_read;
    }
    if (f->host_handle <= 0) return -1;
    if ((u32)f->host_handle & 0x40000000u) {
        psz_host_fs_seek(f->host_handle, (s32)f->pos, 0u);
    }
    n = psz_host_fs_read(f->host_handle, (u32)(unsigned long)dst, (u32)len);
    if (n > 0) f->pos += (u32)n;
    return n;
}

int FUN_02059e40(struct PsZFSFile *f, void *dst, int len, int async) { /* FSi_ReadFileCore */
    (void)async;
    return FUN_0205a150(f, dst, len);
}

int FUN_0205a160(struct PsZFSFile *f, int off, int mode) { /* FS_SeekFile */
    if (!f) return 0;
    if (f->pad0[2] != 0 || ((u32)f->host_handle & 0x40000000u)) {
        int pos;
        switch (mode) {
        case 0: pos = (int)f->start + off; break;
        case 1: pos = (int)f->pos + off; break;
        case 2: pos = (int)f->end + off; break;
        default: return 0;
        }
        if (pos < (int)f->start) pos = (int)f->start;
        if (pos > (int)f->end) pos = (int)f->end;
        f->pos = (u32)pos;
        return 1;
    }
    if (f->host_handle <= 0) return 0;
    if (!psz_host_fs_seek(f->host_handle, off, (u32)mode)) return 0;
    f->pos = psz_host_fs_tell(f->host_handle);
    return 1;
}

/* ---- CARD Backup (Save RAM) -> native macOS psz_save.sav ---- */
void FUN_02055c40(u32 lock_id) { (void)lock_id; } /* CARD_LockBackup */
void FUN_02055c50(u32 lock_id) { (void)lock_id; } /* CARD_UnlockBackup */
int  FUN_020562c0(int type) { (void)type; return 1; } /* CARD_IdentifyBackup -> OK */
int  FUN_02056298(void) { return 1; } /* CARD_GetBackupType -> EEPROM 512kbit */
int  FUN_02055bb8(void) { return 0; } /* CARD_GetResultCode -> CARD_RESULT_SUCCESS */
int  FUN_020c4bfc(void *mgr, int off, void *dst, int len) {
    (void)mgr;
    if (!dst || len <= 0) return 1;
    psz_host_save_read((u32)off, (u32)(unsigned long)dst, (u32)len);
    return 1;
}
int  FUN_020c4ca4(void *mgr, int off, const void *src, int len) {
    (void)mgr;
    if (!src || len <= 0) return 1;
    psz_host_save_write((u32)off, (u32)(unsigned long)src, (u32)len);
    return 1;
}
int  FUN_020561b0(u32 a0, u32 a1, u32 a2, void (*cb)(u32), u32 cb_arg, int is_async, int cmd, int a7, int a8) {
    (void)is_async; (void)a7; (void)a8;
    if (cmd == 6) {
        psz_host_save_read(a0, a1, a2);
    } else if (cmd == 7 || cmd == 8) {
        psz_host_save_write(a1, a0, a2);
    }
    if (cb) {
        if (g_pending_card_cnt >= PSZ_CARD_CB_Q_CAP) {
            flush_pending_card_cb();
        }
        g_pending_card_cb_q[g_pending_card_tail] = cb;
        g_pending_card_arg_q[g_pending_card_tail] = cb_arg;
        g_pending_card_tail = (g_pending_card_tail + 1) % PSZ_CARD_CB_Q_CAP;
        g_pending_card_cnt++;
    }
    return 1;
}

/* ---- GX / PXI / FIFO wait helpers that would spin on DS hardware flags ---- */
extern u32 *DAT_0211ceec;
int FUN_020c4848(void) { /* Async CARD idle check: flush deferred save callback first */
    flush_pending_card_cb();
    if (DAT_0211ceec) {
        return (DAT_0211ceec[2] == 0u || DAT_0211ceec[2] == 3u) ? 1 : 0;
    }
    return 0;
}

/* MI_SendGXCommandAsync / MI_SendGXCommandAsyncFast: forward packed GX FIFO
 * command stream to the host 3D renderer, then complete immediately so
 * NNS_G3dGeFlushBuffer never spins waiting for a hardware DMA IRQ.
 */
void FUN_020651cc(u32 dma_no, const void *src, u32 sz, void (*cb)(void *), void *arg) {
    (void)dma_no;
    if (src && sz) psz_host_gx_fifo((u32)(unsigned long)src, sz);
    if (cb) cb(arg);
}

void FUN_020653d0(u32 dma_no, const void *src, u32 sz, void (*cb)(void *), void *arg) {
    (void)dma_no;
    if (src && sz) psz_host_gx_fifo((u32)(unsigned long)src, sz);
    if (cb) cb(arg);
}

void FUN_0201c914(u32 *flag) { /* NNSi_G3dGeDmaCallback: clear GX FIFO busy flag */
    if (flag) *flag = 0;
}

/* SND_AllocCommand / SND_PushCommand / SND_FlushCommand / SND_RecvCommandReply /
 * SND_GetCurrentTag: keep the ARM9 sound command pipeline non-blocking without ARM7. */
extern u32 DAT_02118600[];
static u32 g_dummy_snd_cmds[32][8];
static u32 g_dummy_snd_idx = 0;

u32 *FUN_02069b70(u32 flag) {
    (void)flag;
    u32 *cmd = g_dummy_snd_cmds[g_dummy_snd_idx++ & 31u];
    cmd[0] = 0;
    return cmd;
}

u32 *FUN_02069bf8(u32 *msg) {
    return msg;
}

u32 FUN_02069c30(u32 flags) {
    (void)flags;
    DAT_02118600[8]++;
    return 1;
}

void *FUN_02069a60(u32 flags) {
    (void)flags;
    return (void *)0;
}

u32 FUN_0206a210(void) {
    return DAT_02118600[8];
}

/* Sound-heap / player helpers (0x020c1814..020c1b50) now run natively from src/arm9/
 * via port/shim/snd_shim.c (NNS_Snd* -> host SDAT/SSEQ/SWAR/STRM audio engine). */

/* Ghidra-missed 7-instruction ARM helper FUN_0205e4ac */
void FUN_0205e4ac(u32 *dst, u32 a, u32 b, u32 c, u32 d) {
    if (dst) *dst = (a | 0x40u) | (b << 8) | (c << 16) | (d << 24);
}

/* GX FIFO 48-byte (12-word) and 64-byte (16-word) matrix/command transfers
 * (MIi_Send48B / MIi_Send64B used by G3_LoadMtx43, G3_MultMtx43, G3_LoadMtx44!) */
void FUN_0205fc58(const u32 *src, volatile u32 *dst) {
    int i;
    if (!src || !dst) return;
    for (i = 0; i < 12; i++) *dst = src[i];
}

void FUN_0205fc7c(const u32 *src, volatile u32 *dst) {
    int i;
    if (!src || !dst) return;
    for (i = 0; i < 16; i++) *dst = src[i];
}

/* Ghidra-missed 3-instruction ctor FUN_02091970 (clears 2 words) */
void FUN_02091970(u32 *p) {
    if (p) { p[0] = 0; p[1] = 0; }
}

/* ---- Nintendo DS Hardware Divider (0x04000280) & Sqrt (0x040002b0) ---- */
static u32 ds_isqrt64(u64 x) {
    u64 res = 0;
    u64 bit = 1ULL << 62;
    while (bit > x) bit >>= 2;
    while (bit != 0) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return (u32)res;
}

static s64 ds_eval_div(s64 *out_rem) {
    u16 cnt = *(volatile u16 *)0x04000280;
    u32 mode = cnt & 3u;
    s64 num, den;
    if (mode == 0) {
        num = (s64)(*(volatile s32 *)0x04000290);
        den = (s64)(*(volatile s32 *)0x04000298);
    } else if (mode == 1) {
        num = *(volatile s64 *)0x04000290;
        den = (s64)(*(volatile s32 *)0x04000298);
    } else {
        num = *(volatile s64 *)0x04000290;
        den = *(volatile s64 *)0x04000298;
    }
    s64 q, r;
    if (den == 0) {
        q = (num < 0) ? 1LL : -1LL;
        r = num;
    } else if (num == (-9223372036854775807LL - 1LL) && den == -1LL) {
        q = num;
        r = 0;
    } else {
        q = num / den;
        r = num % den;
    }
    *(volatile s64 *)0x040002a0 = q;
    *(volatile s64 *)0x040002a8 = r;
    if (out_rem) *out_rem = r;
    return q;
}

static u32 ds_eval_sqrt(void) {
    u16 cnt = *(volatile u16 *)0x040002b0;
    u64 val = (cnt & 1u) ? *(volatile u64 *)0x040002b8 : (u64)(*(volatile u32 *)0x040002b8);
    u32 r = ds_isqrt64(val);
    *(volatile u32 *)0x040002b4 = r;
    return r;
}

s64 FUN_0205c5dc(void) { /* FX_GetDivResultFx64c */
    return ds_eval_div((s64 *)0);
}

u32 FUN_0205c600(void) { /* FX_GetDivResult */
    s64 q = ds_eval_div((s64 *)0);
    return (u32)((q + 0x80000LL) >> 20);
}

u32 FUN_0205c6ac(void) { /* FX_GetSqrtResult */
    return (ds_eval_sqrt() + 512u) >> 10;
}

s32 FUN_0205c574(s32 x) { /* FX_InvSqrt */
    if (x <= 0) return 0;
    *(volatile u16 *)0x04000280 = 1;
    *(volatile u64 *)0x04000290 = (u64)0x1000ULL << 32;
    *(volatile u64 *)0x04000298 = (u64)(u32)x;
    *(volatile u16 *)0x040002b0 = 1;
    *(volatile u32 *)0x040002b8 = 0;
    *(volatile u32 *)0x040002bc = (u32)x;
    s64 inv = ds_eval_div((s64 *)0);
    u32 sq  = ds_eval_sqrt();
    return (s32)((inv * (s64)sq + (1LL << 41)) >> 42);
}

s32 FUN_0205c700(s32 numer, s32 denom) { /* FX_DivS32 */
    if (denom == 0) return 0;
    return numer / denom;
}

s32 FUN_0205c73c(s32 numer, s32 denom) { /* FX_ModS32 */
    if (denom == 0) return 0;
    return numer % denom;
}

s32 FUN_0205c86c(const s32 *v) { /* VEC_Mag */
    u64 sum = (u64)((s64)v[0] * v[0] + (s64)v[1] * v[1] + (s64)v[2] * v[2]);
    return (s32)((ds_isqrt64(sum << 2) + 1u) >> 1);
}

void FUN_0205c8cc(const s32 *src, s32 *dst) { /* VEC_Normalize */
    s64 t = (s64)src[0] * src[0] + (s64)src[1] * src[1] + (s64)src[2] * src[2];
    if (t <= 0) { dst[0] = dst[1] = dst[2] = 0; return; }
    u32 sq = ds_isqrt64((u64)t << 2);
    s64 q = (s64)((1ULL << 56) / (u64)t);
    s64 k = q * (s64)sq;
    dst[0] = (s32)((k * src[0] + (1LL << 44)) >> 45);
    dst[1] = (s32)((k * src[1] + (1LL << 44)) >> 45);
    dst[2] = (s32)((k * src[2] + (1LL << 44)) >> 45);
}

s32 FUN_020bc674(const s32 *a) { /* Vec2_Mag */
    u64 sum = (u64)((s64)a[0] * a[0] + (s64)a[1] * a[1]);
    return (s32)((ds_isqrt64(sum << 2) + 1u) >> 1);
}

/* ---- Ghidra-missed VRAM/palette transfer thunks in D_020ec0ac ---- */
extern void FUN_0205eb64(int, int, int);
extern void FUN_0205ebb8(int, int, int);
extern void FUN_0205ec10(int, int, int);
extern void FUN_0205ec68(int, int, int);
extern void FUN_0205ecc0(int, int, int);
extern void FUN_0205ed14(int, int, int);
extern void FUN_0205ed6c(int, int, int);
extern void FUN_0205edc4(int, int, int);
extern void FUN_0205ee1c(int, int, int);
extern void FUN_0205ee7c(int, int, int);
extern void FUN_0205eedc(int, int, int);
extern void FUN_0205ef3c(int, int, int);
extern void FUN_0205ef9c(int, int, int);
extern void FUN_0205effc(int, int, int);
extern void FUN_0205f05c(int, int, int);
extern void FUN_0205f0bc(int, int, int);
extern void FUN_0205f11c(int, int, int);
extern void FUN_0205f17c(int, int, int);
extern void FUN_0205f1dc(int, int, int);
extern void FUN_0205f23c(int, int, int);
extern void FUN_0205f29c(int, int, int);
extern void FUN_0205f2fc(int, int, int);
extern void FUN_0205f35c(int, int, int);
extern void FUN_0205f3bc(int, int, int);

void FUN_02020278(int a, int b, int c) { FUN_0205f11c(a, b, c); }
void FUN_02020284(int a, int b, int c) { FUN_0205f1dc(a, b, c); }
void FUN_02020290(int a, int b, int c) { FUN_0205f29c(a, b, c); }
void FUN_0202029c(int a, int b, int c) { FUN_0205f35c(a, b, c); }
void FUN_020202a8(int a, int b, int c) { FUN_0205ee1c(a, b, c); }
void FUN_020202b4(int a, int b, int c) { FUN_0205eedc(a, b, c); }
void FUN_020202c0(int a, int b, int c) { FUN_0205ef9c(a, b, c); }
void FUN_020202cc(int a, int b, int c) { FUN_0205f05c(a, b, c); }
void FUN_020202d8(int a, int b, int c) { FUN_0205ef9c(a, b, c); }
void FUN_020202e4(int a, int b, int c) { FUN_0205f05c(a, b, c); }
void FUN_020202f0(int a, int b, int c) { FUN_0205ec10(a, b, c); }
void FUN_020202fc(int a, int b, int c) { FUN_0205eb64(a, b, c); }
void FUN_02020360(int a, int b, int c) { FUN_0205ecc0(a, b, c); }
void FUN_0202036c(int a, int b, int c) { FUN_0205ed6c(a, b, c); }
void FUN_02020378(int a, int b, int c) { FUN_0205f17c(a, b, c); }
void FUN_02020384(int a, int b, int c) { FUN_0205f23c(a, b, c); }
void FUN_02020390(int a, int b, int c) { FUN_0205f2fc(a, b, c); }
void FUN_0202039c(int a, int b, int c) { FUN_0205f3bc(a, b, c); }
void FUN_020203a8(int a, int b, int c) { FUN_0205ee7c(a, b, c); }
void FUN_020203b4(int a, int b, int c) { FUN_0205ef3c(a, b, c); }
void FUN_020203c0(int a, int b, int c) { FUN_0205effc(a, b, c); }
void FUN_020203cc(int a, int b, int c) { FUN_0205f0bc(a, b, c); }
void FUN_020203d8(int a, int b, int c) { FUN_0205effc(a, b, c); }
void FUN_020203e4(int a, int b, int c) { FUN_0205f0bc(a, b, c); }
void FUN_020203f0(int a, int b, int c) { FUN_0205ec68(a, b, c); }
void FUN_020203fc(int a, int b, int c) { FUN_0205ebb8(a, b, c); }
void FUN_02020460(int a, int b, int c) { FUN_0205ed14(a, b, c); }
void FUN_0202046c(int a, int b, int c) { FUN_0205edc4(a, b, c); }

/* ---- ABI return-type override: FUN_020b5e54 (Total DFP stat calculation) ----
 * src/arm9/FUN_020b5e54.c was matched as void (ARM tailcall leaves FUN_020b5eec's
 * int result in r0), whereas wasm32 void discards it so signature_mismatch returned 0,
 * making Armor/Shield/Mag/Status current DFP display as 0 (issue #54). */
extern void FUN_020b6200(void *, void *);
extern s32  FUN_0204db98(void *, s32);
extern void FUN_02039534(void *, void *);
extern s32  FUN_020b5eec(void *, void *, void *, void *, void *);

s32 FUN_020b5e54(void *s, void *p, s32 idx) {
    typedef s32 (*vget_fn)(void *, void *);
    void **vt = *(void ***)s;
    s32 arr[20];
    s32 a[4], b[4], c[4];
    ((vget_fn)vt[2])(s, a);
    ((vget_fn)vt[4])(s, b);
    ((vget_fn)vt[3])(s, c);
    FUN_020b6200(s, arr);
    if (FUN_0204db98(p, 2) || idx != -1) {
        if (idx < 0 || idx >= 4) idx = 4;
        FUN_02039534(&arr[idx * 4], p);
        return FUN_020b5eec(s, a, c, b, arr);
    } else if (FUN_0204db98(p, 0)) {
        return FUN_020b5eec(s, p, c, b, arr);
    } else {
        return FUN_020b5eec(s, a, c, p, arr);
    }
}

/* ---- Live Readable / OCR In-Game NFTR Font Mode (#87) ----
 * Watches SysWork byte 0x027ffd48: 0 = Classic DS NFTR, 1 = Clean Sans-Serif (OCR / MORT).
 * Patches ASCII 0x20..0x7E in the decompressed RTFN CGLP/CWDH buffers live (restorable anytime). */
extern int  FUN_020c39e4(void *);
extern u32  FUN_020ba288(const void *);
extern u32  FUN_020ba2d4(const void *, void *);
extern void *FUN_020ba8bc(u32, int);
extern void FUN_02016cc8(void *, void *);

/* Crisp 5x8 mixed-case sans-serif ASCII bitmap font (0x20..0x7E, bit4=left .. bit0=right).
 * Designed for maximum readability and OCR/MORT accuracy (distinct 0/O, 1/l/I, open counters). */
static const u8 k_clean_ascii_5x8[95][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* ' ' */
    {0x04,0x04,0x04,0x04,0x04,0x00,0x04,0x00}, /* '!' */
    {0x0a,0x0a,0x0a,0x00,0x00,0x00,0x00,0x00}, /* '"' */
    {0x0a,0x1f,0x0a,0x0a,0x1f,0x0a,0x00,0x00}, /* '#' */
    {0x04,0x0f,0x14,0x0e,0x05,0x1e,0x04,0x00}, /* '$' */
    {0x18,0x19,0x02,0x04,0x08,0x13,0x03,0x00}, /* '%' */
    {0x08,0x14,0x14,0x08,0x15,0x12,0x0d,0x00}, /* '&' */
    {0x04,0x04,0x08,0x00,0x00,0x00,0x00,0x00}, /* ''' */
    {0x02,0x04,0x08,0x08,0x08,0x04,0x02,0x00}, /* '(' */
    {0x08,0x04,0x02,0x02,0x02,0x04,0x08,0x00}, /* ')' */
    {0x00,0x04,0x15,0x0e,0x15,0x04,0x00,0x00}, /* '*' */
    {0x00,0x04,0x04,0x1f,0x04,0x04,0x00,0x00}, /* '+' */
    {0x00,0x00,0x00,0x00,0x00,0x04,0x04,0x08}, /* ',' */
    {0x00,0x00,0x00,0x1f,0x00,0x00,0x00,0x00}, /* '-' */
    {0x00,0x00,0x00,0x00,0x00,0x0c,0x0c,0x00}, /* '.' */
    {0x01,0x01,0x02,0x04,0x08,0x10,0x10,0x00}, /* '/' */
    {0x0e,0x11,0x13,0x15,0x19,0x11,0x0e,0x00}, /* '0' */
    {0x04,0x0c,0x04,0x04,0x04,0x04,0x0e,0x00}, /* '1' */
    {0x0e,0x11,0x01,0x06,0x08,0x10,0x1f,0x00}, /* '2' */
    {0x0e,0x11,0x01,0x06,0x01,0x11,0x0e,0x00}, /* '3' */
    {0x02,0x06,0x0a,0x12,0x1f,0x02,0x02,0x00}, /* '4' */
    {0x1f,0x10,0x1e,0x01,0x01,0x11,0x0e,0x00}, /* '5' */
    {0x06,0x08,0x10,0x1e,0x11,0x11,0x0e,0x00}, /* '6' */
    {0x1f,0x01,0x02,0x04,0x04,0x04,0x04,0x00}, /* '7' */
    {0x0e,0x11,0x11,0x0e,0x11,0x11,0x0e,0x00}, /* '8' */
    {0x0e,0x11,0x11,0x0f,0x01,0x02,0x0c,0x00}, /* '9' */
    {0x00,0x0c,0x0c,0x00,0x0c,0x0c,0x00,0x00}, /* ':' */
    {0x00,0x04,0x04,0x00,0x04,0x04,0x08,0x00}, /* ';' */
    {0x02,0x04,0x08,0x10,0x08,0x04,0x02,0x00}, /* '<' */
    {0x00,0x00,0x1f,0x00,0x1f,0x00,0x00,0x00}, /* '=' */
    {0x08,0x04,0x02,0x01,0x02,0x04,0x08,0x00}, /* '>' */
    {0x0e,0x11,0x01,0x02,0x04,0x00,0x04,0x00}, /* '?' */
    {0x0e,0x11,0x17,0x15,0x17,0x10,0x0e,0x00}, /* '@' */
    {0x0e,0x11,0x11,0x1f,0x11,0x11,0x11,0x00}, /* 'A' */
    {0x1e,0x11,0x11,0x1e,0x11,0x11,0x1e,0x00}, /* 'B' */
    {0x0e,0x11,0x10,0x10,0x10,0x11,0x0e,0x00}, /* 'C' */
    {0x1e,0x11,0x11,0x11,0x11,0x11,0x1e,0x00}, /* 'D' */
    {0x1f,0x10,0x10,0x1e,0x10,0x10,0x1f,0x00}, /* 'E' */
    {0x1f,0x10,0x10,0x1e,0x10,0x10,0x10,0x00}, /* 'F' */
    {0x0e,0x11,0x10,0x13,0x11,0x11,0x0f,0x00}, /* 'G' */
    {0x11,0x11,0x11,0x1f,0x11,0x11,0x11,0x00}, /* 'H' */
    {0x0e,0x04,0x04,0x04,0x04,0x04,0x0e,0x00}, /* 'I' */
    {0x07,0x02,0x02,0x02,0x02,0x12,0x0c,0x00}, /* 'J' */
    {0x11,0x12,0x14,0x18,0x14,0x12,0x11,0x00}, /* 'K' */
    {0x10,0x10,0x10,0x10,0x10,0x10,0x1f,0x00}, /* 'L' */
    {0x11,0x1b,0x15,0x15,0x11,0x11,0x11,0x00}, /* 'M' */
    {0x11,0x19,0x15,0x13,0x11,0x11,0x11,0x00}, /* 'N' */
    {0x0e,0x11,0x11,0x11,0x11,0x11,0x0e,0x00}, /* 'O' */
    {0x1e,0x11,0x11,0x1e,0x10,0x10,0x10,0x00}, /* 'P' */
    {0x0e,0x11,0x11,0x11,0x15,0x12,0x0d,0x00}, /* 'Q' */
    {0x1e,0x11,0x11,0x1e,0x14,0x12,0x11,0x00}, /* 'R' */
    {0x0f,0x10,0x10,0x0e,0x01,0x01,0x1e,0x00}, /* 'S' */
    {0x1f,0x04,0x04,0x04,0x04,0x04,0x04,0x00}, /* 'T' */
    {0x11,0x11,0x11,0x11,0x11,0x11,0x0e,0x00}, /* 'U' */
    {0x11,0x11,0x11,0x11,0x11,0x0a,0x04,0x00}, /* 'V' */
    {0x11,0x11,0x11,0x15,0x15,0x1b,0x11,0x00}, /* 'W' */
    {0x11,0x11,0x0a,0x04,0x0a,0x11,0x11,0x00}, /* 'X' */
    {0x11,0x11,0x0a,0x04,0x04,0x04,0x04,0x00}, /* 'Y' */
    {0x1f,0x01,0x02,0x04,0x08,0x10,0x1f,0x00}, /* 'Z' */
    {0x0e,0x08,0x08,0x08,0x08,0x08,0x0e,0x00}, /* '[' */
    {0x10,0x10,0x08,0x04,0x02,0x01,0x01,0x00}, /* '\' */
    {0x0e,0x02,0x02,0x02,0x02,0x02,0x0e,0x00}, /* ']' */
    {0x04,0x0a,0x11,0x00,0x00,0x00,0x00,0x00}, /* '^' */
    {0x00,0x00,0x00,0x00,0x00,0x00,0x1f,0x00}, /* '_' */
    {0x08,0x04,0x00,0x00,0x00,0x00,0x00,0x00}, /* '`' */
    {0x00,0x00,0x0e,0x01,0x0f,0x11,0x0f,0x00}, /* 'a' */
    {0x10,0x10,0x1e,0x11,0x11,0x11,0x1e,0x00}, /* 'b' */
    {0x00,0x00,0x0e,0x11,0x10,0x11,0x0e,0x00}, /* 'c' */
    {0x01,0x01,0x0f,0x11,0x11,0x11,0x0f,0x00}, /* 'd' */
    {0x00,0x00,0x0e,0x11,0x1f,0x10,0x0e,0x00}, /* 'e' */
    {0x06,0x08,0x1e,0x08,0x08,0x08,0x08,0x00}, /* 'f' */
    {0x00,0x00,0x0f,0x11,0x11,0x0f,0x01,0x0e}, /* 'g' */
    {0x10,0x10,0x1e,0x11,0x11,0x11,0x11,0x00}, /* 'h' */
    {0x04,0x00,0x0c,0x04,0x04,0x04,0x0e,0x00}, /* 'i' */
    {0x02,0x00,0x06,0x02,0x02,0x02,0x12,0x0c}, /* 'j' */
    {0x10,0x10,0x12,0x14,0x18,0x14,0x12,0x00}, /* 'k' */
    {0x0c,0x04,0x04,0x04,0x04,0x04,0x0e,0x00}, /* 'l' */
    {0x00,0x00,0x1a,0x15,0x15,0x15,0x15,0x00}, /* 'm' */
    {0x00,0x00,0x1e,0x11,0x11,0x11,0x11,0x00}, /* 'n' */
    {0x00,0x00,0x0e,0x11,0x11,0x11,0x0e,0x00}, /* 'o' */
    {0x00,0x00,0x1e,0x11,0x11,0x1e,0x10,0x10}, /* 'p' */
    {0x00,0x00,0x0f,0x11,0x11,0x0f,0x01,0x01}, /* 'q' */
    {0x00,0x00,0x16,0x19,0x10,0x10,0x10,0x00}, /* 'r' */
    {0x00,0x00,0x0f,0x10,0x0e,0x01,0x1e,0x00}, /* 's' */
    {0x08,0x08,0x1e,0x08,0x08,0x09,0x06,0x00}, /* 't' */
    {0x00,0x00,0x11,0x11,0x11,0x11,0x0f,0x00}, /* 'u' */
    {0x00,0x00,0x11,0x11,0x11,0x0a,0x04,0x00}, /* 'v' */
    {0x00,0x00,0x11,0x11,0x15,0x15,0x0a,0x00}, /* 'w' */
    {0x00,0x00,0x11,0x0a,0x04,0x0a,0x11,0x00}, /* 'x' */
    {0x00,0x00,0x11,0x11,0x11,0x0f,0x01,0x0e}, /* 'y' */
    {0x00,0x00,0x1f,0x02,0x04,0x08,0x1f,0x00}, /* 'z' */
    {0x02,0x04,0x04,0x08,0x04,0x04,0x02,0x00}, /* '{' */
    {0x04,0x04,0x04,0x04,0x04,0x04,0x04,0x00}, /* '|' */
    {0x08,0x04,0x04,0x02,0x04,0x04,0x08,0x00}, /* '}' */
    {0x00,0x08,0x15,0x02,0x00,0x00,0x00,0x00}, /* '~' */
};

typedef struct {
    u8  *nftr;
    u32  nftr_size;
    u8  *cglp_data;
    u8   cell_w, cell_h, bpp;
    u16  cell_len;
    u8  *cwdh_tbl;
    u16  cwdh_first, cwdh_last;
    u16  glyph_idx[95];
    u8   orig_bmp[95][40];
    u8   orig_wdh[95][3];
    u8   ready;
    u8   applied_mode;
} PszNftrPatch;

static PszNftrPatch g_nftr_patch;

static u16 nftr_find_glyph(const u8 *nftr, u32 nsz, u16 code) {
    u32 off = (u32)(*(const u16 *)(nftr + 12));
    u16 nc  = *(const u16 *)(nftr + 14);
    for (u16 ci = 0; ci < nc && off + 8u <= nsz; ci++) {
        u32 csz = *(const u32 *)(nftr + off + 4);
        if (csz < 8u || off + csz > nsz) break;
        if (nftr[off] == 'P' && nftr[off+1] == 'A' && nftr[off+2] == 'M' && nftr[off+3] == 'C') {
            const u8 *b = nftr + off + 8;
            u16 c0 = *(const u16 *)(b + 0);
            u16 c1 = *(const u16 *)(b + 2);
            u16 typ = *(const u16 *)(b + 4);
            if (code >= c0 && code <= c1) {
                if (typ == 0) {
                    return (u16)(*(const u16 *)(b + 12) + (code - c0));
                } else if (typ == 1) {
                    u32 idx_off = 12u + (u32)(code - c0) * 2u;
                    if (off + 8u + idx_off + 2u <= nsz) return *(const u16 *)(b + idx_off);
                } else if (typ == 2) {
                    u16 cnt = *(const u16 *)(b + 12);
                    for (u16 j = 0; j < cnt; j++) {
                        u32 po = 14u + (u32)j * 4u;
                        if (off + 8u + po + 4u > nsz) break;
                        if (*(const u16 *)(b + po) == code) return *(const u16 *)(b + po + 2);
                    }
                }
            }
        }
        off += csz;
    }
    return 0xffffu;
}

static void psz_nftr_init_patch(u8 *nftr, u32 nsz) {
    memset(&g_nftr_patch, 0, sizeof(g_nftr_patch));
    if (!nftr || nsz < 32u) return;
    if (nftr[0] != 'R' || nftr[1] != 'T' || nftr[2] != 'F' || nftr[3] != 'N') return;
    u32 off = (u32)(*(const u16 *)(nftr + 12));
    u16 nc  = *(const u16 *)(nftr + 14);
    for (u16 ci = 0; ci < nc && off + 8u <= nsz; ci++) {
        u32 csz = *(const u32 *)(nftr + off + 4);
        if (csz < 8u || off + csz > nsz) break;
        if (nftr[off] == 'P' && nftr[off+1] == 'L' && nftr[off+2] == 'G' && nftr[off+3] == 'C') {
            g_nftr_patch.cell_w   = nftr[off + 8];
            g_nftr_patch.cell_h   = nftr[off + 9];
            g_nftr_patch.cell_len = *(const u16 *)(nftr + off + 10);
            g_nftr_patch.bpp      = nftr[off + 14];
            g_nftr_patch.cglp_data = nftr + off + 16;
        } else if (nftr[off] == 'H' && nftr[off+1] == 'D' && nftr[off+2] == 'W' && nftr[off+3] == 'C') {
            if (!g_nftr_patch.cwdh_tbl) {
                g_nftr_patch.cwdh_first = *(const u16 *)(nftr + off + 8);
                g_nftr_patch.cwdh_last  = *(const u16 *)(nftr + off + 10);
                g_nftr_patch.cwdh_tbl   = nftr + off + 16;
            }
        }
        off += csz;
    }
    if (!g_nftr_patch.cglp_data || g_nftr_patch.cell_len == 0 || g_nftr_patch.cell_len > 40u ||
        (g_nftr_patch.bpp != 1u && g_nftr_patch.bpp != 2u)) {
        return;
    }
    g_nftr_patch.nftr = nftr;
    g_nftr_patch.nftr_size = nsz;
    for (int i = 0; i < 95; i++) {
        u16 gi = nftr_find_glyph(nftr, nsz, (u16)(0x20 + i));
        g_nftr_patch.glyph_idx[i] = gi;
        if (gi != 0xffffu) {
            u8 *src = g_nftr_patch.cglp_data + (u32)gi * (u32)g_nftr_patch.cell_len;
            if (src + g_nftr_patch.cell_len <= nftr + nsz) {
                for (u16 k = 0; k < g_nftr_patch.cell_len; k++) g_nftr_patch.orig_bmp[i][k] = src[k];
            }
            if (g_nftr_patch.cwdh_tbl && gi >= g_nftr_patch.cwdh_first && gi <= g_nftr_patch.cwdh_last) {
                u8 *w = g_nftr_patch.cwdh_tbl + (u32)(gi - g_nftr_patch.cwdh_first) * 3u;
                g_nftr_patch.orig_wdh[i][0] = w[0];
                g_nftr_patch.orig_wdh[i][1] = w[1];
                g_nftr_patch.orig_wdh[i][2] = w[2];
            }
        }
    }
    g_nftr_patch.ready = 1;
    g_nftr_patch.applied_mode = 0;
}

static void psz_nftr_apply_mode(u8 mode) {
    if (!g_nftr_patch.ready || g_nftr_patch.applied_mode == mode) return;
    u32 cw = g_nftr_patch.cell_w;
    u32 ch = g_nftr_patch.cell_h;
    u32 bpp = g_nftr_patch.bpp;
    u32 clen = g_nftr_patch.cell_len;
    u32 max_px = (bpp == 2u) ? 3u : 1u;
    int y_off = (ch >= 10u) ? 1 : 0;
    for (int i = 0; i < 95; i++) {
        u16 gi = g_nftr_patch.glyph_idx[i];
        if (gi == 0xffffu) continue;
        u8 *dst = g_nftr_patch.cglp_data + (u32)gi * clen;
        if (dst + clen > g_nftr_patch.nftr + g_nftr_patch.nftr_size) continue;
        if (mode == 0u) {
            for (u32 k = 0; k < clen; k++) dst[k] = g_nftr_patch.orig_bmp[i][k];
            if (g_nftr_patch.cwdh_tbl && gi >= g_nftr_patch.cwdh_first && gi <= g_nftr_patch.cwdh_last) {
                u8 *w = g_nftr_patch.cwdh_tbl + (u32)(gi - g_nftr_patch.cwdh_first) * 3u;
                w[0] = g_nftr_patch.orig_wdh[i][0];
                w[1] = g_nftr_patch.orig_wdh[i][1];
                w[2] = g_nftr_patch.orig_wdh[i][2];
            }
        } else {
            /* Compute tight horizontal bounds of the 5x8 glyph for proportional spacing so
             * long dialog lines never clip past DS text boxes while keeping 1px OCR gaps (#87). */
            int min_x = 5, max_x = -1;
            for (int gy = 0; gy < 8; gy++) {
                u8 row = k_clean_ascii_5x8[i][gy];
                for (int gx = 0; gx < 5; gx++) {
                    if (row & (1u << (4 - gx))) {
                        if (gx < min_x) min_x = gx;
                        if (gx > max_x) max_x = gx;
                    }
                }
            }
            int glyph_w = (max_x >= min_x) ? (max_x - min_x + 1) : 0;
            if (min_x > 4) min_x = 0;
            for (u32 k = 0; k < clen; k++) dst[k] = 0u;
            u32 bitpos = 0;
            for (u32 y = 0; y < ch; y++) {
                int gy = (int)y - y_off;
                u8 row = (gy >= 0 && gy < 8) ? k_clean_ascii_5x8[i][gy] : 0u;
                for (u32 x = 0; x < cw; x++) {
                    u32 val = 0u;
                    int gx = (int)x + min_x;
                    if (gx >= 0 && gx < 5 && (row & (1u << (4 - gx)))) val = max_px;
                    u32 byte_i = bitpos >> 3;
                    u32 shift = 8u - bpp - (bitpos & 7u);
                    if (byte_i < clen) dst[byte_i] |= (u8)(val << shift);
                    bitpos += bpp;
                }
            }
            if (g_nftr_patch.cwdh_tbl && gi >= g_nftr_patch.cwdh_first && gi <= g_nftr_patch.cwdh_last) {
                u8 *w = g_nftr_patch.cwdh_tbl + (u32)(gi - g_nftr_patch.cwdh_first) * 3u;
                u8 gw = (i == 0) ? 3u : (u8)(glyph_w > 0 ? glyph_w : 4);
                u8 adv = (i == 0) ? 3u : (u8)(gw + 1u);
                if (adv < 3u) adv = 3u;
                w[0] = 0u;    /* left bearing */
                w[1] = gw;    /* exact glyph width */
                w[2] = adv;   /* crisp proportional advance (1px OCR separation) */
            }
        }
    }
    g_nftr_patch.applied_mode = mode;
}

static void psz_font_sync_mode(void) {
    if (!g_nftr_patch.ready) return;
    u8 want = (*(const volatile u8 *)0x027ffd48u) ? 1u : 0u;
    if (want != g_nftr_patch.applied_mode) {
        psz_nftr_apply_mode(want);
    }
}

int FUN_020c3968(unsigned char *self, const void *path) {
    u32 size;
    if (FUN_020c39e4(self) == 1) return 1;
    size = FUN_020ba288(path);
    if (size != ~0u) {
        *(void **)(self + 12) = (void *)0;
        *(void **)(self + 12) = FUN_020ba8bc(size, 32);
        if (FUN_020ba2d4(path, *(void **)(self + 12)) != ~0u) {
            psz_nftr_init_patch((u8 *)*(void **)(self + 12), size);
            psz_font_sync_mode();
            FUN_02016cc8(self + 4, *(void **)(self + 12));
            return 1;
        }
    }
    return 0;
}

/* ---- Non-extern duplicate data fixes (FUN_020bac04, FUN_020bac54, FUN_020bd0dc) ----
 * Handled via --allow-multiple-definition, with psz_data_arenas_wasm.o placed FIRST!
 */
