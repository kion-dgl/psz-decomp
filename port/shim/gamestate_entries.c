/* Real C implementations of Ghidra-missed Slot-0 GameState entry/update/exit
 * callbacks (from g_GameStateTable[19] @ 0x020ebbbc).
 */
#include "port_host_api.h"

/* ---- State 14: ov005 (Boot / Warning / Sega Logo) ---- */
extern void FUN_overlay_5__0211e7b0(void *);
extern void *FUN_0200d16c(void);
extern int FUN_0200d3a4(void *, int, int);
extern void FUN_020c2d94(int, int, int);
extern void *FUN_0205e1dc(void);
extern void *FUN_0205e40c(void);
extern void *FUN_0205e260(void);
extern void *FUN_0205e464(void);
extern void FUN_0206557c(u32, void *, s32);
extern void *FUN_020c1fc8(void);
extern void FUN_020c212c(void *, int);
extern u8 DAT_overlay_5__0211eaac[];
extern s32 DAT_overlay_5__0211e9b4[];

int FUN_overlay_5__0211e6e8(u8 *self) {
    int i;
    for (i = 0; i < 2; i++) {
        *(s32 *)(self + 16 + i * 8) = 0;
        *(s32 *)(self + 20 + i * 8) = 0;
        *(s32 *)(self + 32 + i * 4) = 0;
        *(s32 *)(self + 8  + i * 4) = 0;
    }
    for (i = 0; i < 2; i++) {
        s32 idx = *(s32 *)(self + 32 + i * 4);
        s32 val = DAT_overlay_5__0211e9b4[i * 3 + idx];
        *(s32 *)(self + 16 + i * 8) = val;
        *(s32 *)(self + 20 + i * 8) = val >> 31;
    }
    *(s32 *)(self + 40) = 1;
    *(s32 *)(self + 44) = 1;
    FUN_020c2d94(1, 2, 0);
    FUN_020c2d94(2, 2, 0);
    return 1;
}

void FUN_overlay_5__0211e74c(u8 *self) {
    u8 *a = *(u8 **)(self + 0);
    u8 *b = *(u8 **)(self + 4);
    if (a) {
        FUN_0206557c(0, FUN_0205e1dc(), *(s32 *)(a + 0x50));
        FUN_0206557c(0, FUN_0205e40c(), *(s32 *)(a + 0x54));
    }
    if (b) {
        FUN_0206557c(0, FUN_0205e260(), *(s32 *)(b + 0x50));
        FUN_0206557c(0, FUN_0205e464(), *(s32 *)(b + 0x54));
    }
    FUN_020c212c(FUN_020c1fc8(), 1);
    FUN_020c212c(FUN_020c1fc8(), 2);
}

void FUN_overlay_5__0211e640(void) {
    psz_host_log((u32)(unsigned long)"[GameState 14: ov005] ENTER");
    if (FUN_overlay_5__0211e6e8(DAT_overlay_5__0211eaac) == 0) {
        FUN_0200d3a4(FUN_0200d16c(), 0, 1);
    }
}

void FUN_overlay_5__0211e660(void) {
    psz_host_log((u32)(unsigned long)"[GameState 14: ov005] EXIT");
    FUN_overlay_5__0211e74c(DAT_overlay_5__0211eaac);
}

void FUN_overlay_5__0211e670(void) {
    FUN_overlay_5__0211e7b0(DAT_overlay_5__0211eaac);
}

/* ---- State 7: ov016 (Mobiclip FMV -> skip cleanly via FUN_02079308(1)!) ---- */
extern void FUN_02079308(int);
void FUN_overlay_16__0211ff04(void) {
    psz_host_log((u32)(unsigned long)"[GameState 7: ov016 Movie] ENTER -> skipping via FUN_02079308(1)");
    FUN_02079308(1);
}

void FUN_overlay_16__02120000(void) {
    /* Mobiclip decoder skipped on native host; transition already queued */
}

void FUN_overlay_16__02120074(void) {
    psz_host_log((u32)(unsigned long)"[GameState 7: ov016 Intro Movie] EXIT");
}

/* ---- State 13: ov006 (Ending & Staff Roll) implemented in port/shim/ov006_ending.c ---- */

/* ---- State 18: ov002 (Quit-to-Title / Safe Exit -> redirect cleanly to Title GS[0]) ---- */
void FUN_overlay_2__0211e690(void) {
    psz_host_log((u32)(unsigned long)"[GameState 18: ov002 QuitToTitle] ENTER -> redirecting to Title GS[0]");
    FUN_0200d3a4(FUN_0200d16c(), 0, 1);
}

void FUN_overlay_2__0211e720(void) {
}

void FUN_overlay_2__0211e6fc(void) {
    psz_host_log((u32)(unsigned long)"[GameState 18: ov002 QuitToTitle] EXIT");
}

/* ---- State 6: ov008 (Disconnect / Save -> redirect cleanly to Title GS[0]) ---- */
void FUN_overlay_8__0211eb5c(void) {
    psz_host_log((u32)(unsigned long)"[GameState 6: ov008 Disconnect] ENTER -> redirecting to Title GS[0]");
    FUN_0200d3a4(FUN_0200d16c(), 0, 1);
}

void FUN_overlay_8__0211ebe8(void) {
}

void FUN_overlay_8__0211ebc4(void) {
    psz_host_log((u32)(unsigned long)"[GameState 6: ov008 Disconnect] EXIT");
}

/* ---- State 10: ov010 (Options / Visual Chat -> Native Port Options menu, B returns to Select File GS[3]) ---- */
extern int  FUN_020bbf6c(u32);
extern int  FUN_020bbf94(u32);
extern void FUN_020c193c(int, int, int, int, int);
extern void FUN_020c2d94(int, int, int);
extern int  FUN_020c2e38(void);
static s32  g_ov10_opt_cursor = 0;
static s32  g_ov10_exiting = 0;

void FUN_overlay_10__02121154(void) {
    psz_host_log((u32)(unsigned long)"[GameState 10: ov010 Options] ENTER");
    g_ov10_opt_cursor = 0;
    g_ov10_exiting = 0;
    FUN_020c2d94(0, 1, 2);
}

void FUN_overlay_10__0212120c(void) {
    if (g_ov10_exiting) {
        if (FUN_020c2e38() == 0) {
            FUN_0200d3a4(FUN_0200d16c(), 3, 0);
        }
        return;
    }
    if (FUN_020c2e38() != 0) return;
    if (FUN_020bbf94(64u)) { /* UP */
        g_ov10_opt_cursor = (g_ov10_opt_cursor + 5) % 6;
        FUN_020c193c(0, 2, 0, 0, -1);
    } else if (FUN_020bbf94(128u)) { /* DOWN */
        g_ov10_opt_cursor = (g_ov10_opt_cursor + 1) % 6;
        FUN_020c193c(0, 2, 0, 0, -1);
    } else if (FUN_020bbf6c(2u) || (FUN_020bbf6c(1u) && g_ov10_opt_cursor == 5)) { /* B or Return to Select File */
        FUN_020c193c(0, 1, 0, 0, -1);
        g_ov10_exiting = 1;
        FUN_020c2d94(0, 2, 2);
    }
}

void FUN_overlay_10__021211f0(void) {
    psz_host_log((u32)(unsigned long)"[GameState 10: ov010 Options] EXIT");
}

/* ---- Safe no-crash redirects for unshimmed DS-only Wi-Fi / Download Play GameStates ---- */
void FUN_overlay_15__021374a4(void) {
    psz_host_log((u32)(unsigned long)"[GameState 2: ov015 WFC Setup] ENTER -> redirecting to Select File GS[3]");
    FUN_0200d3a4(FUN_0200d16c(), 3, 1);
}
void FUN_overlay_15__021374fc(void) {}
void FUN_overlay_15__02137528(void) {}

void FUN_overlay_9__0211e974(void) {
    psz_host_log((u32)(unsigned long)"[GameState 5: ov009 FreePlay/WFC] ENTER -> redirecting to Select File GS[3]");
    FUN_0200d3a4(FUN_0200d16c(), 3, 1);
}
void FUN_overlay_9__0211ec58(void) {}
void FUN_overlay_9__0211ebb8(void) {}

void FUN_overlay_7__0211e7c8(void) {
    psz_host_log((u32)(unsigned long)"[GameState 11: ov007 FriendRoster] ENTER -> redirecting to Select File GS[3]");
    FUN_0200d3a4(FUN_0200d16c(), 3, 1);
}
void FUN_overlay_7__0211e890(void) {}
void FUN_overlay_7__0211e860(void) {}

void FUN_overlay_3__0211e640(void) {
    psz_host_log((u32)(unsigned long)"[GameState 16: ov003 DownloadPlay] ENTER -> redirecting to Title GS[0]");
    FUN_0200d3a4(FUN_0200d16c(), 0, 1);
}
void FUN_overlay_3__0211e670(void) {}
void FUN_overlay_3__0211e660(void) {}

void FUN_overlay_18__0211f2b8(void) {
    psz_host_log((u32)(unsigned long)"[GameState 17: ov018 WFC] ENTER -> redirecting to Select File GS[3]");
    FUN_0200d3a4(FUN_0200d16c(), 3, 1);
}
void FUN_overlay_18__0211f4a4(void) {}
void FUN_overlay_18__0211f44c(void) {}

/* ---- State 0: ov000 (Title Screen) ---- */
extern void FUN_02090ba8(void);
extern void FUN_020c1aac(int, int);
extern void FUN_020c18d8(int, int);
extern void *FUN_02086e3c(void);
extern void FUN_02087458(void *);
extern void FUN_0200cfd8(void);
extern void FUN_02084bc4(void *);
extern void FUN_020c11e4(void);
extern void FUN_02090bd4(void);
extern void *FUN_02090c20(void);
extern void  FUN_02090c2c(void *);
extern void FUN_020c2b84(void *, const char *, int, int, int);
extern int  FUN_020c2438(void *, u32, const char *, int);
extern void FUN_020c20ec(void *);
extern void FUN_020c1ef8(int);
extern void FUN_020c193c(int, int, int, int, int);
extern void FUN_020c32b4(void *, int);
extern int  FUN_020bbf6c(u32);
extern void FUN_02033b9c(void *);
extern void FUN_02033be0(void *);
extern void *FUN_02033d60(void *, u16, int, u16);
extern void FUN_02033db0(void *, void *);
extern void FUN_02033dec(void *, void *, u16);
extern void FUN_02033f30(void *, u16, u16);
extern u16  FUN_02037adc(void *, void *, int);
extern void FUN_02037b88(void *, u16);
extern u16  FUN_02037bd0(void *, void *);
extern void FUN_02037c5c(void *, u16);
extern u16  FUN_02037c88(void *, void *, int, int);
extern void FUN_02037d20(void *, u16);
extern void FUN_02042540(void *, int);
extern void *FUN_020ba374(const char *, u32 *, int);
extern void FUN_020ba8c4(void *);
extern void FUN_0205e4ac(void *, int, int, int, int);
extern void FUN_0205ce8c(int, int, int);
extern u64  FUN_02067e0c(void);
extern u64  FUN_0200d058(void);
extern void FUN_overlay_0__0211ea78(int);
extern void FUN_overlay_0__0211efd0(u32 *, const void *, u64, u64 *);

extern u8  DAT_0211a51c[];
extern u32 DAT_020fcb20;
extern u8  DAT_02108c84[];
extern u8  DAT_0211a208[];
extern u8  DAT_overlay_0__0211f76c[];
extern u8  DAT_overlay_0__0211f0cc[];
extern u8  DAT_overlay_0__0211f0f0[];
extern u8  DAT_overlay_0__0211f0f8[];
extern u8  DAT_overlay_0__0211f100[];
extern u8  DAT_overlay_0__0211f108[];
extern u8  DAT_overlay_0__0211f110[];
extern u8  DAT_overlay_0__0211f11c[];
extern u8  DAT_overlay_0__0211f130[];
extern u8  DAT_overlay_0__0211f148[];
extern u8  DAT_overlay_0__0211f2a8[];
extern u8  DAT_overlay_0__0211f520[];

static void *ov0_load_file(const char *path) {
    u32 out_sz = 0;
    if (!path) return (void *)0;
    void *p = FUN_020ba374(path, &out_sz, 16);
    return p;
}

static void ov0_tick_star(u8 *p, u64 now_ms) {
    u64 next_ms = *(u64 *)(p + 16);
    if (now_ms < next_ms) return;
    s32 frame = *(s32 *)(p + 24) + *(s32 *)(p + 28);
    *(s32 *)(p + 24) = frame;
    if (frame >= 5) {
        *(s32 *)(p + 24) = 4;
        *(s32 *)(p + 28) = -*(s32 *)(p + 28);
        return;
    }
    if (frame < 0) {
        *(s32 *)(p + 24) = 0;
        *(s32 *)(p + 28) = 1;
        *(u64 *)(p + 16) = now_ms + (u64)(*(u32 *)(p + 12));
    }
}

int FUN_overlay_0__0211e77c(u8 *self) {
    int i;
    const char **paths = (const char **)DAT_overlay_0__0211f0cc;
    u32 *ids_top = (u32 *)DAT_overlay_0__0211f11c;
    u32 *ids_sub = (u32 *)DAT_overlay_0__0211f110;

    for (i = 0; i < 8; i++) {
        *(s32 *)(self + 12 + i * 4) = -1;
    }
    *(s32 *)(self + 72) = 0;
    *(u64 *)(self + 60) = 3000ULL;
    *(s32 *)(self + 76) = 0x60000;
    *(s32 *)(self + 0) = 0;
    *(s32 *)(self + 80) = 0;
    *(s32 *)(self + 104) = 0;
    *(s32 *)(self + 84) = 0;
    *(s32 *)(self + 92) = 0;
    *(s32 *)(self + 88) = 0;
    *(s32 *)(self + 68) = -1;
    *(u16 *)(self + 96) = 0xffff;
    *(u16 *)(self + 98) = 0xffff;
    *(u16 *)(self + 102) = 0xffff;
    *(u16 *)(self + 100) = 0xffff;
    *(u64 *)(self + 44) = 0;
    *(u64 *)(self + 52) = 0;

    FUN_020c2b84(self + 4, paths[5], 7, 4, 4);
    FUN_020c2b84(self + 8, paths[8], 3, 0, 1);

    for (i = 0; i < 5; i++) {
        *(s32 *)(self + 12 + i * 4) = FUN_020c2438(FUN_020c1fc8(), ids_top[i], paths[3], 2);
    }
    for (i = 0; i < 3; i++) {
        *(s32 *)(self + 32 + i * 4) = FUN_020c2438(FUN_020c1fc8(), ids_sub[i], paths[4], 1);
    }

    {
        u32 cfg[6];
        const u32 *src = (const u32 *)DAT_overlay_0__0211f130;
        for (i = 0; i < 6; i++) cfg[i] = src[i];
        FUN_02033b9c(cfg);
    }

    {
        u8 *mgr3d = *(u8 **)DAT_02108c84;
        if (mgr3d) {
            u32 idx = *(u32 *)(mgr3d + 100);
            void *sub = *(void **)(mgr3d + 64 + idx * 4);
            if (sub) {
                void (**vtbl)(void *) = *(void (***)(void *))sub;
                if (vtbl && vtbl[28]) vtbl[28](sub);
            }
            *(void **)(self + 80) = ov0_load_file(paths[7]);
            *(void **)(self + 84) = ov0_load_file(paths[6]);
            *(void **)(self + 92) = ov0_load_file(paths[1]);
            *(void **)(self + 88) = ov0_load_file(paths[2]);
            if (*(void **)(self + 80) && *(void **)(self + 84) && *(void **)(self + 88)) {
                u16 h0 = FUN_02037adc(mgr3d, *(void **)(self + 80), 0);
                u16 h1 = FUN_02037c88(mgr3d, *(void **)(self + 84), 0, 0);
                u16 h2 = FUN_02037c88(mgr3d, *(void **)(self + 88), 4, 0);
                u16 h3 = FUN_02037bd0(mgr3d, *(void **)(self + 92));
                *(u16 *)(self + 96) = h0;
                *(u16 *)(self + 98) = h1;
                *(u16 *)(self + 100) = h2;
                *(u16 *)(self + 102) = h3;
                u8 *obj = (u8 *)FUN_02033d60(mgr3d, h0, 1, h1);
                *(u8 **)(self + 104) = obj;
                if (obj) {
                    FUN_02033dec(mgr3d, obj, h2);
                    FUN_02033f30(mgr3d, h0, h3);
                    *(u32 *)(obj + 24) |= 1u;
                    *(u32 *)(obj + 108) = 0;
                    *(u32 *)(obj + 112) = 0;
                    *(u32 *)(obj + 116) = 0;
                    FUN_02042540(obj, 0);
                    FUN_02042540(obj, 4);
                }
            }
        }
    }

    FUN_0205e4ac((void *)0x04000050, 1, 40, 0, 0);
    *(volatile u32 *)0x04000540 = 2u;
    FUN_0205ce8c(1, 0, 1);
    FUN_overlay_0__0211ea78(0);
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffffe0ffu) | 0x1900u;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffffe0ffu) | 0x1900u;
    FUN_020c1ef8(-1);

    {
        u64 now_ms = (FUN_02067e0c() << 6) / 33514ULL;
        u64 rng[3];
        *(u64 *)(self + 44) = now_ms;
        *(u64 *)(self + 60) = now_ms + 3000ULL;
        rng[0] = now_ms;
        rng[1] = 0x5d588b656c078965ULL;
        rng[2] = 0x0000000000269ec3ULL;
        for (i = 0; i < 31; i++) {
            FUN_overlay_0__0211efd0((u32 *)(self + 108 + i * 32), DAT_overlay_0__0211f2a8 + i * 16, now_ms, rng);
        }
        for (i = 0; i < 22; i++) {
            FUN_overlay_0__0211efd0((u32 *)(self + 0x44c + i * 32), DAT_overlay_0__0211f148 + i * 16, now_ms, rng);
        }
    }
    return 1;
}

void FUN_overlay_0__0211ea90(u8 *self) {
    u8 *bg_top = *(u8 **)(self + 4);
    u8 *bg_sub = *(u8 **)(self + 8);
    if (bg_top) {
        FUN_0206557c(0, FUN_0205e1dc(), *(s32 *)(bg_top + 80));
        FUN_0206557c(0, FUN_0205e40c(), *(s32 *)(bg_top + 84));
    }
    if (bg_sub) {
        FUN_0206557c(0, FUN_0205e260(), *(s32 *)(bg_sub + 80));
        FUN_0206557c(0, FUN_0205e464(), *(s32 *)(bg_sub + 84));
    }
    FUN_020c20ec(FUN_020c1fc8());

    if (*(void **)(self + 104)) {
        u8 *mgr3d = *(u8 **)DAT_02108c84;
        FUN_02033db0(mgr3d, *(void **)(self + 104));
        if (mgr3d) {
            FUN_02037d20(mgr3d, *(u16 *)(self + 98));
            FUN_02037d20(mgr3d, *(u16 *)(self + 100));
            FUN_02037c5c(mgr3d, *(u16 *)(self + 102));
            FUN_02037b88(mgr3d, *(u16 *)(self + 96));
        }
    }
    if (*(void **)(self + 84)) { FUN_020ba8c4(*(void **)(self + 84)); *(void **)(self + 84) = (void *)0; }
    if (*(void **)(self + 88)) { FUN_020ba8c4(*(void **)(self + 88)); *(void **)(self + 88) = (void *)0; }
    if (*(void **)(self + 92)) { FUN_020ba8c4(*(void **)(self + 92)); *(void **)(self + 92) = (void *)0; }
    if (*(void **)(self + 80)) { FUN_020ba8c4(*(void **)(self + 80)); *(void **)(self + 80) = (void *)0; }

    {
        u8 *mgr3d = *(u8 **)DAT_02108c84;
        if (mgr3d) {
            u32 idx = *(u32 *)(mgr3d + 100);
            void *sub = *(void **)(mgr3d + 64 + idx * 4);
            if (sub) {
                void (**vtbl)(void *) = *(void (***)(void *))sub;
                if (vtbl && vtbl[29]) vtbl[29](sub);
            }
            FUN_02033be0(mgr3d);
        }
    }

    *(volatile u16 *)0x04000050 = 0;
    FUN_overlay_0__0211ea78(1);
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & 0xffffe0ffu) | 0x1b00u;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffffe0ffu) | 0x1b00u;
}

void FUN_overlay_0__0211ebb8(u8 *self) {
    int i;
    u64 now_ms = (FUN_02067e0c() << 6) / 33514ULL;
    u64 delta_ms = (FUN_0200d058() << 6) / 33514ULL;
    *(u64 *)(self + 52) += delta_ms;
    u64 elapsed = now_ms - *(u64 *)(self + 52);

    if (elapsed >= *(u64 *)(self + 44) + 0x16954ULL) {
        FUN_0200d3a4(FUN_0200d16c(), 7, 1);
    }

    if (*(s32 *)(self + 0) == 0 && FUN_020bbf6c(9) != 0) {
        *(s32 *)(self + 0) = 1;
        FUN_020c193c(0, 3, 0, 0, -1);
    }

    if (*(s32 *)(self + 0) == 2) {
        DAT_0211a208[0] = 0;
        DAT_0211a208[1] = 0;
        DAT_0211a208[2] = 0;
        DAT_0211a208[3] = 0;
        FUN_0200d3a4(FUN_0200d16c(), 3, 1);
        return;
    }

    if (*(s32 *)(self + 68) != -1) {
        if (*(s32 *)(self + 68) == 0) {
            *(s32 *)(self + 72) = -0x1000;
        }
        s32 v = *(s32 *)(self + 72) + *(s32 *)(self + 68);
        *(s32 *)(self + 72) = v;
        if (v >= 0x8000) {
            *(s32 *)(self + 72) = 0x7000;
            *(s32 *)(self + 68) = -*(s32 *)(self + 68);
        } else if (v < 0) {
            *(s32 *)(self + 72) = 0;
            *(s32 *)(self + 68) = -1;
            *(u64 *)(self + 60) = elapsed + 10000ULL;
        }
    } else if (*(u64 *)(self + 60) < elapsed) {
        *(s32 *)(self + 68) = *(s32 *)(DAT_overlay_0__0211f520 + 0);
    }

    for (i = 0; i < 31; i++) {
        ov0_tick_star(self + 108 + i * 32, elapsed);
    }

    if (*(s32 *)(self + 0) == 1) {
        s32 y = *(s32 *)(self + 76) - *(s32 *)(DAT_overlay_0__0211f520 + 4);
        *(s32 *)(self + 76) = y;
        if (y < -0xa000) {
            *(s32 *)(self + 0) = 2;
        }
    }

    for (i = 0; i < 22; i++) {
        ov0_tick_star(self + 0x44c + i * 32, elapsed);
    }
}

void FUN_overlay_0__0211ed80(u8 *self) {
    struct {
        u16 cell;
        u16 flags;
        u16 z;
        u16 pad;
        s32 x;
        s32 y;
    } draw;
    int i;
    const s32 *x_logo = (const s32 *)DAT_overlay_0__0211f0f8;
    const s32 *y_logo = (const s32 *)DAT_overlay_0__0211f100;
    const s32 *x_sub  = (const s32 *)DAT_overlay_0__0211f108;
    const s32 *y_sub  = (const s32 *)DAT_overlay_0__0211f0f0;

    draw.cell = 0;
    draw.flags = 0;
    draw.z = 0;
    draw.pad = 0;

    for (i = 0; i < 2; i++) {
        if (*(s32 *)(self + 12 + i * 4) != -1) {
            draw.cell = (u16)(*(s32 *)(self + 72) >> 12);
            draw.x = x_logo[i] << 12;
            draw.y = y_logo[i] << 12;
            FUN_020c32b4(&draw, i);
        }
    }

    for (i = 0; i < 31; i++) {
        u8 *p = self + 108 + i * 32;
        draw.cell = (u16)(*(s32 *)(p + 24));
        draw.x = (*(s32 *)(p + 4)) << 12;
        draw.y = ((*(s32 *)(p + 8)) + 192) << 12;
        s32 h = *(s32 *)(p + 0) + 2;
        if (h != -1) {
            FUN_020c32b4(&draw, h);
        }
    }

    for (i = 0; i < 2; i++) {
        if (*(s32 *)(self + 12 + i * 4) != -1) {
            draw.cell = (u16)i;
            draw.x = x_sub[i] << 12;
            draw.y = (i == 0) ? *(s32 *)(self + 76) : (y_sub[i] << 12);
            FUN_020c32b4(&draw, 5);
        }
    }

    for (i = 0; i < 22; i++) {
        u8 *p = self + 0x44c + i * 32;
        draw.cell = (u16)(*(s32 *)(p + 24));
        draw.x = (*(s32 *)(p + 4)) << 12;
        draw.y = (*(s32 *)(p + 8)) << 12;
        s32 h = *(s32 *)(p + 0) + 6;
        if (h != -1) {
            FUN_020c32b4(&draw, h);
        }
    }
}

void FUN_overlay_0__0211e640(void) {
    psz_host_log((u32)(unsigned long)"[GameState 0: ov000 Title] ENTER");
    FUN_02090ba8();
    FUN_020c1aac(30, 5);
    FUN_020c18d8(30, 5);
    FUN_02087458(FUN_02086e3c());
    FUN_0200cfd8();
    FUN_02084bc4(DAT_0211a51c);
    FUN_020c11e4();
    DAT_020fcb20 = 1;
    FUN_overlay_0__0211e77c(DAT_overlay_0__0211f76c);
    FUN_020c2d94(0, 1, 0);
}

void FUN_overlay_0__0211e690(void) {
    psz_host_log((u32)(unsigned long)"[GameState 0: ov000 Title] EXIT");
    FUN_02090bd4();
    FUN_overlay_0__0211ea90(DAT_overlay_0__0211f76c);
}

void FUN_overlay_0__0211e6a4(void) {
    FUN_overlay_0__0211ebb8(DAT_overlay_0__0211f76c);
    FUN_overlay_0__0211ed80(DAT_overlay_0__0211f76c);
    {
        void *bm = FUN_02090c20();
        if (bm) FUN_02090c2c(bm);
    }
}

void *FUN_overlay_0__0211e6c0(void *self) {
    return self;
}

void FUN_overlay_0__0211efc0(u32 *p) {
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 1;
}

/* ---- State 3: ov014 (Main Menu / Save Select / New Game) ---- */
extern void *FUN_020ba894(u32);
extern void FUN_020841d0(void *, int);
extern void FUN_020c0734(void);
extern void FUN_0203e6d8(int);
extern void FUN_0203e70c(void);
extern void FUN_020afe0c(void *, void *, u32);
extern void FUN_020afe88(void *);
extern void FUN_02093b50(void);
extern void FUN_02093b74(void);
extern void FUN_020907d4(void);
extern void FUN_020907f8(void);
extern void FUN_020c1988(int);
extern void FUN_0200d0e4(int);
extern int  FUN_02087138(void *);
extern void *FUN_020870c4(void *);
extern void FUN_020c4434(void *);
extern void FUN_020b2234(void *, void *);
extern int  FUN_020bbf94(u32);
extern int  FUN_020c2e38(void);
extern int  FUN_02084be8(void *);
extern int  FUN_020940dc(void);

extern void *FUN_overlay_14__02120a04(void *, int);
extern void *FUN_overlay_14__0211fe40(void *);
extern void *FUN_overlay_14__02120084(void *);
extern void FUN_overlay_14__02120050(void);
extern void *FUN_overlay_14__02120078(void);
extern void FUN_overlay_14__021204ec(void *, u32, void *);
extern void FUN_overlay_14__02120574(void *);
extern void FUN_overlay_14__02120654(void *);
extern void FUN_overlay_14__02120764(void *, void *);

extern u8 DAT_0211a9c4[];
extern u8 DAT_overlay_14__0212198c[];
extern u8 DAT_overlay_14__021219a0[];
extern u8 DAT_overlay_14__021219a8[];
extern u8 DAT_overlay_14__02122184[];
extern u8 DAT_overlay_14__0212218c[];
extern u8 DAT_overlay_14__02122198[];
extern u8 DAT_overlay_14__021221a0[];
extern u8 DAT_overlay_14__021221ac[];

void FUN_overlay_14__0212002c(void) {
    if (*(void **)DAT_overlay_14__02122184 == (void *)0) {
        void *p = FUN_020ba894(0x98);
        if (p) p = FUN_overlay_14__02120084(p);
        *(void **)DAT_overlay_14__02122184 = p;
    }
}

void *FUN_overlay_14__021211e0(void) {
    void *p = FUN_020ba894(80);
    if (p) FUN_overlay_14__02120a04(p, 1);
    return p;
}

void *FUN_overlay_14__021211f4(void) {
    void *p = FUN_020ba894(8);
    if (p) FUN_overlay_14__0211fe40(p);
    return p;
}

void *FUN_overlay_14__02121220(void) {
    void *p = FUN_020ba894(80);
    if (p) FUN_overlay_14__02120a04(p, 0);
    return p;
}

static void *ov14_create_page(s32 page_id, u32 param) {
    typedef void *(*FactoryFn)(u32);
    FactoryFn *tbl = (FactoryFn *)DAT_overlay_14__0212198c;
    if (page_id >= 0 && page_id < 5 && tbl[page_id]) {
        return tbl[page_id](param);
    }
    return (void *)0;
}

static void ov14_clear_disp_plane(u32 mask) {
    volatile u32 *dc = (volatile u32 *)0x04000000;
    u32 cur = (*dc >> 8) & 0x1fu;
    cur &= ~mask;
    *dc = (*dc & 0xffffe0ffu) | (cur << 8);
}

static int ov14_can_accept_input(u8 *st) {
    s16 s = *(s16 *)(st + 8);
    return (s == 0 || s == 4) ? 1 : 0;
}

void FUN_overlay_14__02121414(u8 *st) {
    FUN_overlay_14__02120050();
    void *page = *(void **)(st + 4);
    if (page) {
        void (**vtbl)(void *) = *(void (***)(void *))page;
        if (vtbl && vtbl[5]) vtbl[5](page);
        *(void **)(st + 4) = (void *)0;
    }
    FUN_020b2234(st + 8, DAT_overlay_14__021219a0);
    *(u32 *)(st + 16) = 0;
}

void *FUN_overlay_14__02121770(u8 *st) {
    const u32 *d = (const u32 *)DAT_overlay_14__021219a0;
    *(u32 *)(st + 0) = 0;
    *(u32 *)(st + 4) = 0;
    *(u32 *)(st + 8) = d[0];
    *(u32 *)(st + 12) = d[1];
    *(u32 *)(st + 16) = 0;
    FUN_overlay_14__02121414(st);
    return st;
}

void FUN_overlay_14__02121268(void) {
    extern void  FUN_0207820c(void);
    extern void *FUN_02096488(void);
    extern void  FUN_02096984(void *);
    extern void  FUN_02084d98(void);
    int i;
    psz_host_log((u32)(unsigned long)"[GameState 3: ov014 Main Menu] ENTER");
    /* Reset stale session spawn/quest/party/player-slot state on return to Main Menu /
     * Character Select so switching or reloading characters (esp. Lv 1) never inherits
     * a previous character's return-spawn coords or party slots (#96/#98). */
    FUN_0207820c();
    {
        void *nm = FUN_02096488();
        if (nm) FUN_02096984(nm);
    }
    FUN_02084d98();
    ov14_clear_disp_plane(1);
    ov14_clear_disp_plane(2);
    ov14_clear_disp_plane(4);
    ov14_clear_disp_plane(8);
    FUN_02084bc4(DAT_0211a51c);
    {
        u32 cfg[6];
        const u32 *src = (const u32 *)DAT_overlay_14__021219a8;
        for (i = 0; i < 6; i++) cfg[i] = src[i];
        FUN_02033b9c(cfg);
    }
    {
        u8 *mgr3d = *(u8 **)DAT_02108c84;
        if (mgr3d) {
            void *sub = *(void **)(mgr3d + 64 + (*(u32 *)(mgr3d + 100)) * 4);
            if (sub) FUN_020841d0(sub, 2);
        }
    }
    FUN_020c0734();
    FUN_0203e6d8(0);
    FUN_020afe0c(DAT_0211a9c4, DAT_overlay_14__021221ac, 50u << 12);
    FUN_02090ba8();
    FUN_020c1aac(23, 5);
    FUN_020c18d8(23, 5);
    FUN_02093b50();
    FUN_020907d4();
    FUN_overlay_14__02121414(DAT_overlay_14__02122198);

    {
        s8 mode = (s8)DAT_0211a208[0];
        if (mode == 2) {
            *(s32 *)(DAT_overlay_14__0212218c + 12) = 2;
        } else {
            *(s32 *)(DAT_overlay_14__0212218c + 12) = 0;
        }
        DAT_0211a208[0] = 0;
    }
    FUN_overlay_14__0212002c();
    FUN_0200d0e4(0);

    if (*(s32 *)(DAT_overlay_14__0212218c + 12) != 0) {
        void *char_view = FUN_overlay_14__02120078();
        if (char_view && FUN_02087138(FUN_02086e3c()) != 0) {
            void *slot = FUN_020870c4(FUN_02086e3c());
            u8 tmp[64];
            FUN_020c4434(tmp + 8);
            FUN_020c4434(tmp + 24);
            FUN_overlay_14__02120764(tmp, slot);
            if (tmp[3] != 0) {
                u8 *save_mgr = (u8 *)FUN_02086e3c();
                FUN_overlay_14__021204ec(char_view, *(u32 *)(save_mgr + 56), tmp);
            } else {
                FUN_overlay_14__02120574(char_view);
            }
        }
    }

    *(u32 *)(DAT_overlay_14__0212218c + 28) = 0;
    if (*(void **)(DAT_overlay_14__0212218c + 16) == (void *)0) {
        s32 pid = *(s32 *)(DAT_overlay_14__0212218c + 12);
        *(void **)(DAT_overlay_14__0212218c + 16) = ov14_create_page(pid, 0);
    }

    {
        u8 *gsm = (u8 *)FUN_0200d16c();
        s32 prev = *(s32 *)(gsm + 16);
        if (prev == 0 || prev == 9) {
            *(s16 *)(DAT_overlay_14__0212218c + 20) = 1;
        } else {
            *(s16 *)(DAT_overlay_14__0212218c + 20) = 2;
            FUN_020c2d94(*(s32 *)(DAT_overlay_14__0212218c + 28), 1, 2);
        }
    }
}

void FUN_overlay_14__02121444(void) {
    psz_host_log((u32)(unsigned long)"[GameState 3: ov014 Main Menu] EXIT");
    FUN_overlay_14__02121414(DAT_overlay_14__02122198);
    FUN_020907f8();
    FUN_02093b74();
    FUN_020afe88(DAT_0211a9c4);
    FUN_020c1988(0);
    FUN_02090bd4();
    FUN_0203e70c();
    {
        u8 *mgr3d = *(u8 **)DAT_02108c84;
        if (mgr3d) FUN_02033be0(mgr3d);
    }
}

static s32 g_all_slots_dirty = 1;

static void ov14_switch_bank_page(u8 *g, void **page_io, u32 *trans, s32 new_bank, s32 land_row) {
    extern void psz_port_set_save_page_now(s32);
    extern void FUN_overlay_14__021205c8(void *);
    void *page = *page_io;
    void (**vt_old)(void *) = page ? *(void (***)(void *))page : (void (**)(void *))0;
    void *cv = FUN_overlay_14__02120078();
    psz_port_set_save_page_now(new_bank);
    if (cv) {
        FUN_overlay_14__021205c8(cv);
        FUN_overlay_14__02120574(cv);
        ((u32 *)cv)[19] = ~0u;
        ((u32 *)cv)[36] = 0u;
    }
    if (vt_old && vt_old[5]) vt_old[5](page);
    page = ov14_create_page(0, 0);
    *(void **)(g + 16) = page;
    *(s32 *)(g + 12) = 0;
    *page_io = page;
    if (page && land_row > 0) {
        typedef int (*DirFn)(void *, void *, int);
        void **vt = *(void ***)page;
        s32 step;
        for (step = 0; step < land_row && step < 4; step++) {
            if (vt && vt[2]) ((DirFn)vt[2])(page, trans, 1);
        }
    }
    FUN_020c193c(0, 2, 0, 0, -1);
}

void FUN_overlay_14__02121484(void) {
    u32 trans[2];
    const u32 *def = (const u32 *)DAT_overlay_14__021219a0;
    u8 *g = DAT_overlay_14__0212218c;
    FUN_0200d0e4(0);
    trans[0] = def[0];
    trans[1] = def[1];

    void *page = *(void **)(g + 16);
    if (page) {
        /* 15 Character Save Slots (seamless vertical scroll + L/R fast page jump on Select File) */
        if (*(s32 *)(g + 12) == 0 && ov14_can_accept_input(DAT_overlay_14__02122198)) {
            extern s32 psz_ov14_poll_save_page_switch(void);
            extern s32 psz_port_get_save_page(void);
            if (psz_ov14_poll_save_page_switch()) {
                ov14_switch_bank_page(g, &page, trans, psz_port_get_save_page(), 0);
            }
        }
        if (ov14_can_accept_input(DAT_overlay_14__02122198)) {
            typedef int (*BtnFn)(void *, void *);
            typedef int (*DirFn)(void *, void *, int);
            void **vt = *(void ***)page;
            s32 pid = *(s32 *)(g + 12);
            s32 cur = (s32)((u32 *)page)[1];
            extern s32 psz_port_get_save_page(void);
            s32 spg = psz_port_get_save_page();
            if (FUN_020bbf6c(1)) {
                if (vt[0] && ((BtnFn)vt[0])(page, trans)) {
                    g_all_slots_dirty = 1;
                    FUN_020c193c(0, 0, 0, 0, -1);
                }
            } else if (FUN_020bbf6c(2)) {
                if (vt[1] && ((BtnFn)vt[1])(page, trans)) FUN_020c193c(0, 1, 0, 0, -1);
            } else if (FUN_020bbf94(64)) {
                /* UP */
                if (pid == 0 && cur == 0 && spg > 0) {
                    ov14_switch_bank_page(g, &page, trans, spg - 1, 2);
                } else if (pid == 0 && cur == 0 && spg == 0) {
                    if (vt[2]) { ((DirFn)vt[2])(page, trans, 0); ((DirFn)vt[2])(page, trans, 0); } /* jump to row 3 (Options) */
                    FUN_020c193c(0, 2, 0, 0, -1);
                } else if (pid == 0 && (cur == 3 || cur == 4)) {
                    if (spg != 4) {
                        ov14_switch_bank_page(g, &page, trans, 4, 2);
                    } else {
                        while ((s32)((u32 *)page)[1] > 2) {
                            if (vt[2]) ((DirFn)vt[2])(page, trans, 0); else break;
                        }
                        FUN_020c193c(0, 2, 0, 0, -1);
                    }
                } else {
                    if (vt[2] && ((DirFn)vt[2])(page, trans, 0)) FUN_020c193c(0, 2, 0, 0, -1);
                }
            } else if (FUN_020bbf94(128)) {
                /* DOWN */
                if (pid == 0 && cur == 2 && spg < 4) {
                    ov14_switch_bank_page(g, &page, trans, spg + 1, 0);
                } else if (pid == 0 && cur == 2 && spg == 4) {
                    if (vt[2] && ((DirFn)vt[2])(page, trans, 1)) FUN_020c193c(0, 2, 0, 0, -1);
                } else if (pid == 0 && (cur == 3 || cur == 4)) {
                    if (spg != 0) {
                        ov14_switch_bank_page(g, &page, trans, 0, 0);
                    } else {
                        while ((s32)((u32 *)page)[1] != 0) {
                            if (vt[2]) ((DirFn)vt[2])(page, trans, 1); else break;
                        }
                        FUN_020c193c(0, 2, 0, 0, -1);
                    }
                } else {
                    if (vt[2] && ((DirFn)vt[2])(page, trans, 1)) FUN_020c193c(0, 2, 0, 0, -1);
                }
            } else if (FUN_020bbf94(32)) {
                /* LEFT: on side-by-side footer (Options | Return to Title), switch to Options (3) */
                if (pid == 0 && cur == 4) {
                    if (vt[2] && ((DirFn)vt[2])(page, trans, 0)) FUN_020c193c(0, 2, 0, 0, -1);
                } else if (vt[2] && ((DirFn)vt[2])(page, trans, 2)) FUN_020c193c(0, 2, 0, 0, -1);
            } else if (FUN_020bbf94(16)) {
                /* RIGHT: on side-by-side footer (Options | Return to Title), switch to Return to Title (4) */
                if (pid == 0 && cur == 3) {
                    if (vt[2] && ((DirFn)vt[2])(page, trans, 1)) FUN_020c193c(0, 2, 0, 0, -1);
                } else if (vt[2] && ((DirFn)vt[2])(page, trans, 3)) FUN_020c193c(0, 2, 0, 0, -1);
            }
        }
        {
            typedef void (*TickFn)(void *, void *);
            void **vt = *(void ***)page;
            if (vt[3]) ((TickFn)vt[3])(page, trans);
        }
        if (ov14_can_accept_input(DAT_overlay_14__02122198)) {
            FUN_020b2234(DAT_overlay_14__021221a0, trans);
        }
    }

    {
        void *cv = FUN_overlay_14__02120078();
        if (cv) FUN_overlay_14__02120654(cv);
    }

    s16 state = *(s16 *)(g + 20);
    s16 tcmd = *(s16 *)trans;
    switch (state) {
    case 1:
        *(s16 *)(g + 20) = 2;
        FUN_020c2d94(*(s32 *)(g + 28), 1, 2);
        break;
    case 2:
        if (FUN_020c2e38() == 0) {
            *(s16 *)(g + 20) = 3;
        }
        break;
    case 3:
        FUN_020b2234(DAT_overlay_14__021221a0, DAT_overlay_14__021219a0);
        break;
    case 4: {
        s32 next_page = *(s16 *)(g + 22);
        void *old = *(void **)(g + 16);
        if (old) {
            void (**vt)(void *) = *(void (***)(void *))old;
            if (vt && vt[5]) vt[5](old);
            *(void **)(g + 16) = (void *)0;
        }
        *(void **)(g + 16) = ov14_create_page(next_page, *(u32 *)(g + 24));
        *(s32 *)(g + 12) = next_page;
        FUN_020b2234(DAT_overlay_14__021221a0, DAT_overlay_14__021219a0);
        break;
    }
    case 5:
    case 6:
    case 7:
        if (tcmd >= 5 && tcmd <= 7) {
            s32 sc = tcmd - 5;
            if (sc >= 0 && sc < 3) *(s32 *)(g + 28) = sc;
            FUN_020c2d94(*(s32 *)(g + 28), 2, 2);
        }
        if (FUN_020c2e38() == 0) {
            s32 next_page = *(s16 *)(g + 22);
            void *old = *(void **)(g + 16);
            if (old) {
                void (**vt)(void *) = *(void (***)(void *))old;
                if (vt && vt[5]) vt[5](old);
                *(void **)(g + 16) = (void *)0;
            }
            *(void **)(g + 16) = ov14_create_page(next_page, *(u32 *)(g + 24));
            *(s32 *)(g + 12) = next_page;
            *(s16 *)(g + 20) = 2;
            FUN_020c2d94(*(s32 *)(g + 28), 1, 2);
        }
        break;
    case 11:
        if (tcmd == 11) {
            *(s32 *)(g + 28) = 0;
            FUN_020c2d94(0, 2, 2);
        }
        if (FUN_020c2e38() == 0) {
            s32 next_st = *(s16 *)(g + 22);
            if (FUN_02084be8(DAT_0211a51c) != 0 && next_st == 1 && FUN_020940dc() != 0) {
                FUN_overlay_14__02120050();
            } else {
                FUN_0200d3a4(FUN_0200d16c(), next_st, 0);
            }
        }
        break;
    case 12:
        *(s16 *)(g + 20) = 11;
        *(s32 *)(g + 28) = 0;
        FUN_020c2d94(0, 2, 2);
        break;
    default:
        break;
    }
}

/* ============================================================================
 * Shared ARM9 helper: FUN_020afe88 (0x020afe88, clears 28-int array)
 * ============================================================================ */
void FUN_020afe88(void *p) {
    u32 *arr = (u32 *)p;
    int i;
    for (i = 0; i < 28; i++) arr[i] = 0;
}

extern void *DAT_0211a59c;
extern u8    DAT_020faec8[];
extern void  FUN_020c183c(u32);
extern void  FUN_020c189c(int, int);
extern void  FUN_020c1a08(void *, int);
void FUN_02090bd4(void) {
    int i;
    FUN_020c1988(0);
    if (DAT_0211a59c) {
        FUN_020c183c(((u32 *)DAT_0211a59c)[4]);
    }
    for (i = 0; i < 6; i++) {
        FUN_020c189c(0, i);
    }
    FUN_020c1a08(DAT_020faec8, 5);
    if (DAT_0211a59c) {
        void (**vt)(void *) = *(void (***)(void *))DAT_0211a59c;
        if (vt && vt[1]) vt[1](DAT_0211a59c);
        DAT_0211a59c = (void *)0;
    }
}

/* ============================================================================
 * GameState 9: ov011 (Character Creation)
 *   Enter  = FUN_overlay_11__02122008
 *   Exit   = FUN_overlay_11__0212219c
 *   Update = FUN_overlay_11__021221fc
 * ============================================================================ */
extern void FUN_02033b9c(void *);
extern void FUN_02033be0(void *);
extern void FUN_0204f298(void);
extern void FUN_0204f2d4(void);
extern int  FUN_020870e8(void *, void *);
extern void FUN_020c1ec4(int, int);
extern u32  FUN_020c1814(void);
extern void FUN_0206e8c0(void *);
extern void FUN_020c193c(int, int, int, int, int);

extern void FUN_overlay_11__0212135c(int);
extern void FUN_overlay_11__02122fc8(void *);
extern void FUN_overlay_11__02123058(void *);
extern int  FUN_overlay_11__021229e8(void *, void *);
extern void FUN_overlay_11__02122a38(void *, void *);
extern void FUN_overlay_11__02122c14(void *);
extern void FUN_overlay_11__02122c54(void *, void *);
extern void FUN_overlay_11__02122d2c(void *, void *);
extern void FUN_0204644c(void);
extern void *FUN_0204a580(void);
extern void FUN_0204a794(void *);
extern void FUN_0204adbc(void *);
extern void FUN_020c2b68(void *);
extern void FUN_020ba8ac(void *);

extern u8 DAT_overlay_11__0212498c[];

extern u8 DAT_02108c84[];
extern u8 DAT_0211a1f4[];
extern u8 DAT_overlay_11__021238a8[];
extern u8 DAT_overlay_11__021238b8[];
extern u8 DAT_overlay_11__021238c8[];
extern u8 DAT_overlay_11__0212395c[];
extern u8 DAT_overlay_11__02123964[];
extern u8 DAT_overlay_11__02124b10[];
extern u8 DAT_overlay_11__02124b1c[];
extern u8 DAT_overlay_11__02124b24[];
extern u8 DAT_overlay_11__02124b30[];
extern u8 DAT_overlay_11__02156b38[];
extern u8 DAT_overlay_11__02156b48[];
extern u8 DAT_overlay_11__02156b58[];

void *FUN_overlay_11__02121324(int idx, int arg) {
    if (idx < 0 || idx >= 4) return (void *)0;
    void *(*fn)(int) = ((void *(**)(int))DAT_overlay_11__021238b8)[idx];
    return fn ? fn(arg) : (void *)0;
}

void FUN_overlay_11__0211e7c8(void *p) { (void)p; }
void FUN_overlay_11__0211e9b0(void *p) { (void)p; }
void FUN_overlay_11__021211a0(void *p) { (void)p; }
void FUN_overlay_11__021213b8(u32 *p) { if (p) { p[0] = 0; p[1] = 0; } }

void *FUN_overlay_11__02122afc(u8 *self) {
    int i;
    *(void **)(self + 0) = DAT_overlay_11__0212498c;
    for (i = 0; i < 5; i++) {
        void *e = *(void **)(self + 24 + i * 4);
        if (e) FUN_0204adbc(e);
    }
    FUN_0204644c();
    {
        void *cam = *(void **)(self + 20);
        if (cam) {
            void (**vt)(void *) = *(void (***)(void *))cam;
            if (vt && vt[1]) vt[1](cam);
            *(void **)(self + 20) = (void *)0;
        }
    }
    FUN_overlay_11__02122c14(self);
    FUN_020c2b68(self + 4);
    return self;
}

void *FUN_overlay_11__02122b44(u8 *self) {
    FUN_overlay_11__02122afc(self);
    FUN_020ba8ac(self);
    return self;
}

void FUN_overlay_11__02122f00(u8 *self) {
    u8 *app = DAT_overlay_11__02156b38;
    void *ef = FUN_0204a580();
    if (ef) FUN_0204a794(ef);
    if (FUN_overlay_11__021229e8(self + 8, app) == 0) {
        FUN_overlay_11__02122c54(self, app);
        FUN_overlay_11__02122a38(self + 8, app);
        return;
    }
    if (app[44] != self[16] || (*(u32 *)(self + 48) & 1u) != 0) {
        FUN_overlay_11__02122d2c(self, app);
        FUN_overlay_11__02122a38(self + 8, app);
    }
}

void FUN_overlay_11__02121344(int idx) {
    if (idx < 0 || idx >= 4) return;
    void (*fn)(void) = ((void (**)(void))DAT_overlay_11__021238a8)[idx];
    if (fn) fn();
}

void *FUN_overlay_11__02121374(int idx) {
    if (idx < 0 || idx >= 4) return (void *)0;
    void *(*fn)(void) = ((void *(**)(void))DAT_overlay_11__021238c8)[idx];
    return fn ? fn() : (void *)0;
}

int FUN_overlay_11__02121390(int a, int b) {
    if (a < 0 || a >= 4 || b < 0 || b >= 4) return 0;
    u32 *tbl = (u32 *)DAT_overlay_11__021238a8;
    return (tbl[a] != tbl[b]) ? 1 : 0;
}

void FUN_overlay_11__02122f98(u8 *d) {
    d[36] = 0xff;
    d[37] = 0;
    d[38] = 0;
    d[39] = 0;
    d[40] = 0;
    d[41] = 0xfe;
    d[44] = 0;
}

void FUN_overlay_11__02122f68(u8 *d) {
    FUN_0206557c(0, d, 36);
    d[32] = 0;
    d[34] = 0;
    d[33] = 0;
    FUN_overlay_11__02122f98(d);
    *(u32 *)(d + 48) = 0;
}

void *FUN_overlay_11__021232b8(u8 *p) {
    FUN_020c4434(p);
    FUN_020c4434(p + 16);
    return p;
}

int FUN_overlay_11__02122560(u8 *ctx) {
    s16 st = *(s16 *)(ctx + 8);
    return (st == 0 || st == 4) ? 1 : 0;
}

void FUN_overlay_11__0212216c(u8 *ctx) {
    FUN_overlay_11__0212135c(*(s32 *)(ctx + 0));
    {
        void *page = *(void **)(ctx + 4);
        if (page) {
            void (**vt)(void *) = *(void (***)(void *))page;
            if (vt && vt[5]) vt[5](page);
            *(void **)(ctx + 4) = (void *)0;
        }
    }
    FUN_020b2234(ctx + 8, DAT_overlay_11__0212395c);
    *(u32 *)(ctx + 16) = 0;
}

void FUN_overlay_11__02122008(void) {
    u32 cfg[6];
    int i;
    psz_host_log((u32)(unsigned long)"[GameState 9: ov011 CharCreate] ENTER");
    for (i = 0; i < 6; i++) cfg[i] = ((u32 *)DAT_overlay_11__02123964)[i];
    FUN_02033b9c(cfg);
    FUN_0203e6d8(0);
    FUN_0204f298();
    FUN_020afe0c(DAT_0211a9c4, DAT_overlay_11__02124b30, 50u << 12);
    FUN_overlay_11__02122f68(DAT_overlay_11__02156b38);

    if ((s8)DAT_0211a208[1] == 1 && FUN_02087138(FUN_02086e3c()) == 1) {
        u8 tmp[104]; /* FUN_020870e8 writes 100 bytes */
        FUN_020c4434(tmp + 0);
        FUN_020c4434(tmp + 16);
        if (FUN_020870e8(FUN_02086e3c(), tmp) == 1) {
            for (i = 0; i < 8; i++) {
                ((u16 *)DAT_overlay_11__02156b38)[i] = ((u16 *)(tmp + 0))[i];
                ((u16 *)DAT_overlay_11__02156b48)[i] = ((u16 *)(tmp + 16))[i];
            }
            for (i = 0; i < 12; i++) {
                DAT_overlay_11__02156b58[i] = tmp[32 + i];
            }
            FUN_overlay_11__02122fc8(DAT_overlay_11__02156b38);
        }
    }

    FUN_02090ba8();
    FUN_020c1aac(21, 5);
    FUN_020c18d8(21, 5);
    FUN_02093b50();
    FUN_overlay_11__0212216c(DAT_overlay_11__02124b1c);

    {
        u8 *g = DAT_overlay_11__02124b10;
        *(s32 *)(g + 12) = 0;
        *(s32 *)(g + 28) = 0;
        if ((s8)DAT_0211a208[1] == 1) *(s32 *)(g + 12) = 1;
        FUN_overlay_11__02121344(*(s32 *)(g + 12));
        if (*(void **)(g + 16) == (void *)0) {
            *(void **)(g + 16) = FUN_overlay_11__02121324(*(s32 *)(g + 12), 0);
        }
        *(s16 *)(g + 20) = 1;
    }
    FUN_020c1ec4(25, 0);
    *(u32 *)(DAT_overlay_11__02156b38 + 48) = FUN_020c1814();
    if ((s8)DAT_0211a208[1] == 1) {
        FUN_overlay_11__02123058(DAT_overlay_11__02156b38);
    }
}

void FUN_overlay_11__0212219c(void) {
    psz_host_log((u32)(unsigned long)"[GameState 9: ov011 CharCreate] EXIT");
    g_all_slots_dirty = 1;
    FUN_overlay_11__0212216c(DAT_overlay_11__02124b1c);
    FUN_02093b74();
    FUN_020c1ec4(25, 0);
    FUN_020c1988(0);
    FUN_02090bd4();
    FUN_020afe88((u32 *)DAT_0211a9c4);
    FUN_0204f2d4();
    if (*(void **)DAT_0211a1f4) FUN_0206e8c0(*(void **)DAT_0211a1f4);
    FUN_0203e70c();
    if (*(void **)DAT_02108c84) FUN_02033be0(*(void **)DAT_02108c84);
    DAT_0211a208[1] = 0;
}

void FUN_overlay_11__021221fc(void) {
    u32 trans[2];
    u32 dummy[2];
    u8 *g = DAT_overlay_11__02124b10;
    s16 st;
    s16 tcmd;
    void *page;

    FUN_0200d0e4(0);
    dummy[0] = trans[0] = ((u32 *)DAT_overlay_11__0212395c)[0];
    dummy[1] = trans[1] = ((u32 *)DAT_overlay_11__0212395c)[1];

    page = *(void **)(g + 16);
    if (page) {
        if (FUN_overlay_11__02122560(DAT_overlay_11__02124b1c) != 0) {
            if (FUN_020bbf6c(1)) {
                int (**vt)(void *, void *) = *(int (***)(void *, void *))page;
                if (vt && vt[0] && vt[0](page, trans)) FUN_020c193c(0, 0, 0, 0, -1);
            } else if (FUN_020bbf6c(2)) {
                int (**vt)(void *, void *) = *(int (***)(void *, void *))page;
                if (vt && vt[1] && vt[1](page, trans)) FUN_020c193c(0, 1, 0, 0, -1);
            } else if (FUN_020bbf94(0x40)) {
                int (**vt)(void *, void *, int) = *(int (***)(void *, void *, int))page;
                if (vt && vt[2] && vt[2](page, trans, 0)) FUN_020c193c(0, 2, 0, 0, -1);
            } else if (FUN_020bbf94(0x80)) {
                int (**vt)(void *, void *, int) = *(int (***)(void *, void *, int))page;
                if (vt && vt[2] && vt[2](page, trans, 1)) FUN_020c193c(0, 2, 0, 0, -1);
            } else if (FUN_020bbf94(0x20)) {
                int (**vt)(void *, void *, int) = *(int (***)(void *, void *, int))page;
                /* On horizontal Race Select (page 0, sub_cursor 0), Left moves to previous race */
                int dir = (*(s32 *)(g + 12) == 0 && ((u32 *)page)[9] == 0u) ? 0 : 2;
                if (vt && vt[2] && vt[2](page, trans, dir)) FUN_020c193c(0, 2, 0, 0, -1);
            } else if (FUN_020bbf94(0x10)) {
                int (**vt)(void *, void *, int) = *(int (***)(void *, void *, int))page;
                /* On horizontal Race Select (page 0, sub_cursor 0), Right moves to next race */
                int dir = (*(s32 *)(g + 12) == 0 && ((u32 *)page)[9] == 0u) ? 1 : 3;
                if (vt && vt[2] && vt[2](page, trans, dir)) FUN_020c193c(0, 2, 0, 0, -1);
            }
        }
        {
            void (**vt)(void *, void *) = *(void (***)(void *, void *))page;
            if (vt && vt[3]) vt[3](page, trans);
        }
        if (FUN_overlay_11__02122560(DAT_overlay_11__02124b1c) != 0) {
            FUN_020b2234(DAT_overlay_11__02124b24, trans);
        }
    }

    {
        void *sub = FUN_overlay_11__02121374(*(s32 *)(g + 12));
        if (sub) {
            void (**vt)(void *) = *(void (***)(void *))sub;
            if (vt && vt[0]) vt[0](sub);
        }
    }

    st = *(s16 *)(g + 20);
    tcmd = (s16)(trans[0] & 0xffffu);
    switch (st) {
    case 1:
        page = *(void **)(g + 16);
        if (page) {
            void (**vt)(void *, void *) = *(void (***)(void *, void *))page;
            if (vt && vt[3]) vt[3](page, dummy);
        }
        *(s16 *)(g + 20) = 2;
        FUN_020c2d94(*(s32 *)(g + 28), 1, 2);
        if (FUN_020c2e38() == 0) {
            FUN_020b2234(DAT_overlay_11__02124b24, DAT_overlay_11__0212395c);
        }
        break;
    case 2:
        if (FUN_020c2e38() == 0) {
            FUN_020b2234(DAT_overlay_11__02124b24, DAT_overlay_11__0212395c);
        }
        break;
    case 3:
        FUN_020b2234(DAT_overlay_11__02124b24, DAT_overlay_11__0212395c);
        break;
    case 4: {
        s32 next_page = *(s16 *)(g + 22);
        int differ = FUN_overlay_11__02121390(*(s32 *)(g + 12), next_page);
        void *old = *(void **)(g + 16);
        if (old) {
            void (**vt)(void *) = *(void (***)(void *))old;
            if (vt && vt[5]) vt[5](old);
            *(void **)(g + 16) = (void *)0;
        }
        if (differ) FUN_overlay_11__0212135c(*(s32 *)(g + 12));
        if (differ) FUN_overlay_11__02121344(next_page);
        *(void **)(g + 16) = FUN_overlay_11__02121324(next_page, *(s32 *)(g + 24));
        *(s32 *)(g + 12) = next_page;
        break;
    }
    case 5:
    case 6:
    case 7:
        if (tcmd >= 5 && tcmd <= 7) {
            s32 sc = tcmd - 5;
            if (sc >= 0 && sc < 3) *(s32 *)(g + 28) = sc;
            FUN_020c2d94(*(s32 *)(g + 28), 2, 2);
        }
        if (FUN_020c2e38() == 0) {
            s32 next_page = *(s16 *)(g + 22);
            int differ = FUN_overlay_11__02121390(*(s32 *)(g + 12), next_page);
            void *old = *(void **)(g + 16);
            if (old) {
                void (**vt)(void *) = *(void (***)(void *))old;
                if (vt && vt[5]) vt[5](old);
                *(void **)(g + 16) = (void *)0;
            }
            if (differ) FUN_overlay_11__0212135c(*(s32 *)(g + 12));
            if (differ) FUN_overlay_11__02121344(next_page);
            *(void **)(g + 16) = FUN_overlay_11__02121324(next_page, *(s32 *)(g + 24));
            *(s32 *)(g + 12) = next_page;
            if ((u32)next_page <= 1u) {
                *(s16 *)(g + 20) = 1;
            } else {
                *(s16 *)(g + 20) = 2;
                FUN_020c2d94(*(s32 *)(g + 28), 1, 2);
            }
        }
        break;
    case 11:
        if (tcmd == 11) {
            *(s32 *)(g + 28) = 0;
            FUN_020c2d94(0, 2, 2);
        }
        if (FUN_020c2e38() == 0) {
            s32 next_st = *(s16 *)(g + 22);
            FUN_0200d3a4(FUN_0200d16c(), next_st, 0);
            /* Disable BG0 3D layer bit in DISPCNT_A (0x04000000) */
            {
                volatile u32 *dispcnt = (volatile u32 *)0x04000000u;
                u32 v = *dispcnt;
                u32 layers = ((v >> 8) & 0x1fu) & ~1u;
                *dispcnt = (v & 0xffffe0ffu) | (layers << 8);
            }
        }
        break;
    case 12:
        *(s16 *)(g + 20) = 11;
        *(s32 *)(g + 28) = 0;
        FUN_020c2d94(0, 2, 2);
        break;
    default:
        break;
    }

    {
        s8 race = (s8)DAT_overlay_11__02156b58[0];
        int bgm_arg = 0;
        if (race == 1) bgm_arg = 1;
        else if (race == 2) bgm_arg = 2;
        FUN_020c1ec4(24, bgm_arg);
    }
}

/* ============================================================================
 * Read-only Frontend UI Snapshot Export (Title / Select File / Mode / CharCreate)
 * Shared by macOS/Windows/Linux SDL2, Web HTML5, Android, and PS Vita hosts.
 * ============================================================================ */
#include "../host_mac/psz_frontend_state.h"

static PszFrontendSlot g_all_slots_cache[15];

extern u32   FUN_overlay_11__02123008(const void *, int);
extern void *FUN_02072af0(void);
extern void *FUN_02077930(void);
extern void  FUN_02077b30(void *, void *);
extern void *FUN_02077c44(void *, s32, s32);
extern void *FUN_020b07b0(void *);
extern void *FUN_020b0828(void *);
extern void *FUN_020b08a0(void *);
extern void  FUN_02039534(void *, void *);
extern int   FUN_020b5b64(void *, void *, int);
extern int   FUN_020b5c64(void *, void *, int);
extern int   FUN_020b5d54(void *, void *, int);
extern int   FUN_020b5e54(void *, void *, int);
extern int   FUN_020b5f5c(void *, void *, int);
extern void *FUN_overlay_4__0211fa60(void);
extern void *FUN_overlay_4__0212066c(void);
extern int   FUN_overlay_4__02121884(void *);
extern int   FUN_overlay_4__02121abc(void *);
extern void *DAT_02108d04;
extern void *DAT_02108c64;
extern u8   *FUN_020b77e4(void);
extern u8   *FUN_020b7798(void *, s32);
extern u8   *FUN_02032ca0(void *, s32);
extern s32   FUN_02032f00(void *, s32);
extern s32   FUN_02032f3c(void *, s32, s32);
extern s32   FUN_02032854(void *);
extern s32   FUN_02085438(void);
extern s32   FUN_0208546c(void);
extern u8   *FUN_0208555c(s32);
extern u8   *FUN_020856f4(s32);
extern void  FUN_020c193c(s32, s32, s32, s32, s32);

#include "../host_mac/psz_field_map.h"
#include "../host_mac/psz_shop_state.h"

extern void psz_ov12_query_shop_ui(PszShopUiState *out);
extern int  psz_inline_shop_cam_active(void);
extern int  psz_inline_npc_active(void);
extern void psz_inline_shop_query_ui(PszShopUiState *out);
#include "../host_mac/psz_submenu_state.h"
#include "../host_mac/psz_quick_menu_state.h"

extern u8    g_ov004_mem[];
extern int   FUN_0209ca8c(char *, const void *);
extern void *FUN_0209e0b0(const void *);
extern int   FUN_02084900(const void *);
extern u32   FUN_020849d4(const void *);
extern void *FUN_02084568(const void *);
extern void *FUN_020845a8(const void *);
extern void *FUN_020845fc(const void *);
extern void *FUN_02084638(const void *);
extern int   FUN_0203a1fc(const void *);
extern void *FUN_020b00ac(void *, int);
extern int   FUN_020b0494(void *);
extern s32   FUN_020b077c(void *);
extern s32   FUN_020b07f4(void *);
extern s32   FUN_020b086c(void *);
extern s32   FUN_020b08e4(void *, u32);
extern s32   FUN_0208a094(const void *);
extern int   FUN_020a8b1c(const void *);
extern int   FUN_020a8bb0(const void *);
extern int   FUN_020a8898(int *, int *, int *, int *, const void *, int);
extern int   FUN_020a7c64(int);
extern int   FUN_020a8c38(const void *, const void *);
extern void *FUN_02077c18(void *, s32);
extern u32   FUN_overlay_4__02120084(void *, s32);
extern void *FUN_0208f068(void);
extern void *FUN_0208efa8(void *, int, int, int);
extern u32   FUN_02077d98(void *);
extern u8    g_arm9_mem[];

static PszFrontendUiState g_psz_frontend_ui;
static PszFieldMapState   g_psz_field_map;
static PszShopUiState     g_psz_shop_ui;
static PszSubmenuUiState  g_psz_sub_ui;
static PszQuickWeaponState g_psz_quick_weapons;
static s32                g_psz_field_map_overlay = 0;

static void sub_copy_clean(char *dst, int cap, const char *src) {
    int oi = 0;
    const u8 *s = (const u8 *)src;
    if (!dst || cap <= 0) return;
    if (!s) { dst[0] = '\0'; return; }
    while (*s && oi < cap - 1) {
        u8 c = *s++;
        if (c == 1u) break;
        if (c == '\r') continue;
        if (c == '\n') {
            dst[oi++] = ' ';
        } else if (c >= 0x20u && c <= 0x7eu) {
            dst[oi++] = (char)c;
        } else if (c == 0x81u && *s) {
            u8 c2 = *s++;
            if (c2 == 0x40u) dst[oi++] = ' ';
            else if (c2 == 0x42u) dst[oi++] = '.';
            else if (c2 == 0x41u || c2 == 0x43u) dst[oi++] = ',';
            else if (c2 == 0x46u) dst[oi++] = ':';
            else if (c2 == 0x48u) dst[oi++] = '?';
            else if (c2 == 0x49u) dst[oi++] = '!';
            else if (c2 == 0x5bu || c2 == 0x5cu || c2 == 0x7cu) dst[oi++] = '-';
            else if (c2 == 0x66u || c2 == 0x67u) dst[oi++] = '\'';
            else if (c2 == 0x69u || c2 == 0x6au) dst[oi++] = '(';
            else if (c2 == 0x6bu) dst[oi++] = ')';
        } else if (c == 0x82u && *s) {
            u8 c2 = *s++;
            if (c2 >= 0x4fu && c2 <= 0x58u) dst[oi++] = (char)('0' + (c2 - 0x4fu));
            else if (c2 >= 0x60u && c2 <= 0x79u) dst[oi++] = (char)('A' + (c2 - 0x60u));
            else if (c2 >= 0x81u && c2 <= 0x9au) dst[oi++] = (char)('a' + (c2 - 0x81u));
        } else if (c >= 0x80u && *s) {
            s++;
        }
    }
    while (oi > 0 && dst[oi - 1] == ' ') oi--;
    dst[oi] = '\0';
}

static int sub_app_str(char *dst, int cap, int pos, const char *s) {
    if (!dst || !s || cap <= 0) return pos;
    while (*s && pos < cap - 1) dst[pos++] = *s++;
    dst[pos] = '\0';
    return pos;
}

static int sub_app_int(char *dst, int cap, int pos, s32 v) {
    char tmp[16];
    int n = 0;
    u32 uv;
    if (v < 0) {
        if (pos < cap - 1) dst[pos++] = '-';
        uv = (u32)(-v);
    } else {
        uv = (u32)v;
    }
    if (uv == 0u) tmp[n++] = '0';
    else {
        while (uv > 0u && n < 15) { tmp[n++] = (char)('0' + (uv % 10u)); uv /= 10u; }
    }
    while (n > 0 && pos < cap - 1) dst[pos++] = tmp[--n];
    if (pos < cap) dst[pos] = '\0';
    return pos;
}

static int sub_app_2d(char *dst, int cap, int pos, s32 v) {
    if (v < 0) v = 0;
    if (v < 10) pos = sub_app_str(dst, cap, pos, "0");
    return sub_app_int(dst, cap, pos, v);
}

static void sub_add_stat(PszSubmenuUiState *out, const char *lbl, const char *val, s32 delta) {
    if (out->stat_count >= PSZ_SUB_MAX_STATS) return;
    PszSubmenuStat *st = &out->stats[out->stat_count++];
    sub_copy_clean(st->label, (int)sizeof(st->label), lbl);
    sub_copy_clean(st->value, (int)sizeof(st->value), val);
    st->delta = delta;
}

static void sub_add_stat_cmp(PszSubmenuUiState *out, const char *lbl, s32 cur, s32 delta) {
    char vbuf[24];
    int p = sub_app_int(vbuf, (int)sizeof(vbuf), 0, cur);
    if (delta != 0) {
        p = sub_app_str(vbuf, (int)sizeof(vbuf), p, (delta > 0) ? " (+" : " (");
        p = sub_app_int(vbuf, (int)sizeof(vbuf), p, delta);
        sub_app_str(vbuf, (int)sizeof(vbuf), p, ")");
    }
    sub_add_stat(out, lbl, vbuf, delta);
}

static int sub_item_rarity(const u8 *item) {
    if (!item) return 1;
    u8 cat = item[0];
    if (cat == 0u) {
        if (item[1] == 0x11u) return 1;
        u8 *d = (u8 *)FUN_02084568(item);
        if (d) return (int)((u32)(*(u16 *)(d + 0x0a)) >> 11) + 1;
    } else if (cat == 1u) {
        u8 *d = (u8 *)FUN_020845a8(item);
        if (d) return (int)(*(u16 *)d & 0x1fu) + 1;
    } else if (cat == 2u) {
        u8 *d = (u8 *)FUN_020845fc(item);
        if (d) return (int)(d[0] & 0x1fu) + 1;
    } else if (cat == 3u) {
        u8 *d = (u8 *)FUN_02084638(item);
        if (d) return (int)(*(u16 *)d & 0x1fu) + 1;
    }
    return 1;
}

static const char *sub_item_cat_name(const u8 *item) {
    static const char *const kWeap[18] = {
        "Weapon", "Saber", "Sword", "Dagger", "Spear", "Claw", "Shield",
        "Double Saber", "Handgun", "Rifle", "Gunblade", "Mech Gun",
        "Bazooka", "Laser Cannon", "Rod", "Wand", "Slicer", "Mag"
    };
    if (!item) return "Item";
    if (item[0] == 0u) return (item[1] < 18u) ? kWeap[item[1]] : "Weapon";
    if (item[0] == 1u) return "Armor";
    if (item[0] == 2u) return "Unit";
    if (item[0] == 3u) {
        if (item[1] == 0u) return "Consumable";
        if (item[1] == 2u) return "Technique Disk";
        if (item[1] == 4u) return "Grinder";
        return "Item";
    }
    return "Item";
}

static void sub_fill_mag_stats(PszSubmenuUiState *out, const u8 *mag, const u8 *feed_item) {
    u32 w1 = *(const u32 *)(mag + 4);
    u32 w2 = *(const u32 *)(mag + 8);
    s32 lv    = FUN_0208a094(mag);
    s32 sync  = (s32)(((w1 & 0xfe000000u) >> 25) & 0x7fu);
    s32 pow   = (s32)((w1 >> 18) & 0x7fu);
    s32 guard = (s32)((w1 >> 11) & 0x7fu);
    s32 hit   = (s32)((w1 >> 4)  & 0x7fu);
    s32 mind  = (s32)((w2 >> 24) & 0x7fu);
    s32 pbar  = (s32)(w1 & 0x0fu);
    s32 gbar  = (s32)((w2 >> 20) & 0x0fu);
    s32 hbar  = (s32)((w2 >> 16) & 0x0fu);
    s32 mbar  = (s32)((w2 >> 12) & 0x0fu);
    s32 hungry = FUN_020a8b1c(mag) ? 1 : 0;
    int d0 = 0, d1 = 0, d2 = 0, d3 = 0;
    if (feed_item && FUN_0203a1fc(feed_item) == 0) {
        if (FUN_020a8898(&d0, &d1, &d2, &d3, feed_item, FUN_020a7c64((s32)mag[3]))) {
            if (FUN_020a8c38(mag, feed_item)) {
                if (d0 > 0) d0++; else if (d0 < 0) d0--;
                if (d1 > 0) d1++; else if (d1 < 0) d1--;
                if (d2 > 0) d2++; else if (d2 < 0) d2--;
                if (d3 > 0) d3++; else if (d3 < 0) d3--;
            }
        }
    }

    out->mag_active        = 1;
    out->mag_lv            = lv;
    out->mag_sync          = sync;
    out->mag_hungry        = hungry;
    out->mag_stat_lv[0]    = pow;
    out->mag_stat_lv[1]    = guard;
    out->mag_stat_lv[2]    = hit;
    out->mag_stat_lv[3]    = mind;
    out->mag_stat_bar[0]   = (pbar > 10) ? 10 : pbar;
    out->mag_stat_bar[1]   = (gbar > 10) ? 10 : gbar;
    out->mag_stat_bar[2]   = (hbar > 10) ? 10 : hbar;
    out->mag_stat_bar[3]   = (mbar > 10) ? 10 : mbar;
    out->mag_stat_delta[0] = d0;
    out->mag_stat_delta[1] = d1;
    out->mag_stat_delta[2] = d2;
    out->mag_stat_delta[3] = d3;

    /* Populate localized Photon Blast & Nature strings (matches FUN_02089c30 case 2) */
    {
        void *strings = FUN_0208f068();
        s32 lang = (s32)FUN_02077d98(FUN_02077930());
        const s32 *pb_keys  = (const s32 *)(g_arm9_mem + (0x020f3f24u - 0x02000000u));
        const s32 *nat_keys = (const s32 *)(g_arm9_mem + (0x020f3fa0u - 0x02000000u));
        s32 pb_kind  = FUN_020a8bb0(mag);
        s32 pb_valid = 0;
        s32 pb_key   = 0;
        s32 nat_kind = (s32)((w2 >> 8) & 0x0fu);
        s32 nat_key  = 1;
        if (lv >= 10 && pb_kind >= 0 && pb_kind < 5) {
            pb_key = pb_keys[pb_kind];
            if (pb_key != 0) pb_valid = 1;
        }
        if (lv >= 10 && nat_kind >= 0 && nat_kind < 12 && pb_valid == 1) {
            nat_key = nat_keys[nat_kind];
        }
        if (strings) {
            const char *pbs = (const char *)FUN_0208efa8(strings, lang, 3, pb_key);
            const char *nts = (const char *)FUN_0208efa8(strings, lang, 3, nat_key);
            sub_copy_clean(out->mag_pb_name, (int)sizeof(out->mag_pb_name), (pbs && pbs[0]) ? pbs : "None");
            sub_copy_clean(out->mag_nature_name, (int)sizeof(out->mag_nature_name), (nts && nts[0]) ? nts : "None");
        } else {
            sub_copy_clean(out->mag_pb_name, (int)sizeof(out->mag_pb_name), "None");
            sub_copy_clean(out->mag_nature_name, (int)sizeof(out->mag_nature_name), "None");
        }
    }

    /* Keep fallback text stats populated for non-desktop hosts (Web/Android/Vita) */
    {
        char lvbuf[24];
        sub_app_int(lvbuf, (int)sizeof(lvbuf), 0, lv);
        sub_add_stat(out, "Mag Level", lvbuf, 0);
    }
    sub_add_stat_cmp(out, "Power", pow, (pbar + d0 >= 10 && lv < 100) ? 1 : 0);
    sub_add_stat_cmp(out, "Guard", guard, (gbar + d1 >= 10 && lv < 100) ? 1 : 0);
    sub_add_stat_cmp(out, "Hit",   hit,   (hbar + d2 >= 10 && lv < 100) ? 1 : 0);
    sub_add_stat_cmp(out, "Mind",  mind,  (mbar + d3 >= 10 && lv < 100) ? 1 : 0);
    sub_add_stat(out, "Feed Status", hungry ? "Ready" : "Full", hungry ? 1 : 0);
}

extern int   FUN_0208b604(void *, void *);
extern int   FUN_0208b670(void *, void *);
extern int   FUN_0208b6b0(void *, void *);
extern int   FUN_0208b99c(void *, void *);
extern int   FUN_0208b7d0(void *, void *);
extern int   FUN_0208b21c(void *, int, int);
extern void *FUN_02088c7c(void);
extern int   FUN_020848d0(int, int);

/* Populate exact original DS row item icon (FUN_0208b6b0/670 fortified red or FUN_0208b604 normal)
 * and left status badge (1 = blue [E] equipped, 2 = red [X] cannot equip/use). */
static void sub_fill_row_item_icon(PszSubmenuRow *r, const u8 *item, int is_equipped, int check_usable) {
    if (!r) return;
    r->icon_bank = 255u;
    r->icon_spr = 0u;
    r->status_badge = is_equipped ? 1u : 0u;
    if (!item) return;

    if (FUN_0208b6b0((void *)0, (void *)item) == 1) {
        int ic = FUN_0208b670((void *)0, (void *)item);
        if (ic >= 56 && ic <= 59) {
            r->icon_bank = 1u;
            r->icon_spr  = (u8)(ic - 56);
        }
    } else {
        u8 hdr[4];
        hdr[0] = item[0]; hdr[1] = item[1]; hdr[2] = item[2]; hdr[3] = item[3];
        int ic = FUN_0208b604((void *)0, hdr);
        if (ic >= 0x20 && ic <= 0x28) {
            r->icon_bank = 0u;
            r->icon_spr  = (u8)(ic - 0x20);
        }
    }

    if (!is_equipped && check_usable && FUN_0203a1fc((void *)item) == 0) {
        void *imgr = FUN_02088c7c();
        if (!FUN_0208b99c((void *)0, (void *)item) || (imgr && FUN_0208b7d0(imgr, (void *)item) == 0)) {
            r->status_badge = 2u;
        }
    }
}

static void sub_fill_item_detail(PszSubmenuUiState *out, const u8 *ent, u8 *sm, void *stat_ctx, int cmp_unit_slot) {
    char nbuf[36];
    const char *desc;
    if (!ent || FUN_0203a1fc(ent) != 0) return;

    out->detail_valid = 1;
    out->detail_rarity = sub_item_rarity(ent);
    out->detail_class_mask = 0u;
    out->detail_player_cls_grp = -1;
    if (sm && FUN_02087138(sm) != 0) {
        char *p = (char *)FUN_020870c4(sm);
        if (p) out->detail_player_cls_grp = FUN_020848d0((s8)p[32], (s8)p[34]);
        if (ent[0] == 0u && ent[1] != 0x11u) {
            u8 *wd = (u8 *)FUN_02084568(ent);
            if (wd) out->detail_class_mask = ((*(const u32 *)wd) >> 20) & 0x7fu;
        } else if (ent[0] == 1u) {
            u8 *ad = (u8 *)FUN_020845a8(ent);
            if (ad) out->detail_class_mask = ((u32)(*(const u16 *)(ad + 14)) >> 2) & 0x7fu;
        } else if (ent[0] == 3u && ent[1] == 1u) {
            u32 m = 0u;
            int ci;
            for (ci = 0; ci < 7; ci++) {
                if (FUN_0208b21c((void *)0, (int)ent[2], ci)) m |= (1u << ci);
            }
            out->detail_class_mask = m;
        }
    }
    nbuf[0] = '\0';
    if (FUN_0209ca8c(nbuf, ent) == 1) {
        sub_copy_clean(out->detail_name, (int)sizeof(out->detail_name), nbuf);
    }
    {
        int p = sub_app_str(out->detail_subtitle, (int)sizeof(out->detail_subtitle), 0, sub_item_cat_name(ent));
        if ((ent[0] == 0u && ent[1] != 0x11u) || ent[0] == 1u) {
            u32 grind = ((*(const u32 *)(ent + 4)) >> 25) & 0x7fu;
            if (grind > 0u) {
                p = sub_app_str(out->detail_subtitle, (int)sizeof(out->detail_subtitle), p, "  +");
                sub_app_int(out->detail_subtitle, (int)sizeof(out->detail_subtitle), p, (s32)grind);
            }
        }
    }
    desc = (const char *)FUN_0209e0b0(ent);
    sub_copy_clean(out->detail_desc, (int)sizeof(out->detail_desc), desc ? desc : "");

    /* Special case: Mag (cat 0, sub 0x11) */
    if (ent[0] == 0u && ent[1] == 0x11u) {
        sub_fill_mag_stats(out, ent, (const u8 *)0);
        return;
    }

    if (stat_ctx && sm && FUN_02087138(sm) != 0) {
        u8 eq_weap[16], eq_arm[16];
        FUN_02039534(eq_weap, FUN_020b07b0(sm));
        FUN_02039534(eq_arm,  FUN_020b0828(sm));
        if (ent[0] == 0u) {
            u8 *wd = (u8 *)FUN_02084568(ent);
            s32 b_atp = FUN_020b5b64(stat_ctx, eq_weap, -1);
            s32 n_atp = FUN_020b5b64(stat_ctx, (void *)ent, -1);
            s32 b_ata = FUN_020b5c64(stat_ctx, eq_weap, -1);
            s32 n_ata = FUN_020b5c64(stat_ctx, (void *)ent, -1);
            s32 b_mst = FUN_020b5d54(stat_ctx, eq_weap, -1);
            s32 n_mst = FUN_020b5d54(stat_ctx, (void *)ent, -1);
            sub_add_stat_cmp(out, "ATP", n_atp, n_atp - b_atp);
            sub_add_stat_cmp(out, "ATA", n_ata, n_ata - b_ata);
            if (n_mst != b_mst || n_mst > 0) sub_add_stat_cmp(out, "MST", n_mst, n_mst - b_mst);
            if (wd && wd[7] > 0u) {
                char lb[16]; int p = sub_app_str(lb, 16, 0, "Lv ");
                sub_app_int(lb, 16, p, (s32)wd[7]);
                sub_add_stat(out, "Lv Required", lb, 0);
            }
        } else if (ent[0] == 1u) {
            u8 *ad = (u8 *)FUN_020845a8(ent);
            s32 b_dfp = FUN_020b5e54(stat_ctx, eq_arm, -1);
            s32 n_dfp = FUN_020b5e54(stat_ctx, (void *)ent, -1);
            s32 b_evp = FUN_020b5f5c(stat_ctx, eq_arm, -1);
            s32 n_evp = FUN_020b5f5c(stat_ctx, (void *)ent, -1);
            s32 slots = (s32)((*(const u32 *)(ent + 4) >> 22) & 7u);
            sub_add_stat_cmp(out, "DFP", n_dfp, n_dfp - b_dfp);
            sub_add_stat_cmp(out, "EVP", n_evp, n_evp - b_evp);
            if (slots <= 4) {
                char sb[16]; sub_app_int(sb, 16, 0, slots);
                sub_add_stat(out, "Unit Slots", sb, 0);
            }
            if (ad && ad[13] > 0u) {
                char lb[16]; int p = sub_app_str(lb, 16, 0, "Lv ");
                sub_app_int(lb, 16, p, (s32)ad[13]);
                sub_add_stat(out, "Lv Required", lb, 0);
            }
        } else if (ent[0] == 2u) {
            int us = (cmp_unit_slot >= 0 && cmp_unit_slot < 4) ? cmp_unit_slot : 0;
            s32 b_atp = FUN_020b5b64(stat_ctx, eq_weap, -1);
            s32 n_atp = FUN_020b5b64(stat_ctx, (void *)ent, us);
            s32 b_ata = FUN_020b5c64(stat_ctx, eq_weap, -1);
            s32 n_ata = FUN_020b5c64(stat_ctx, (void *)ent, us);
            s32 b_dfp = FUN_020b5e54(stat_ctx, eq_arm, -1);
            s32 n_dfp = FUN_020b5e54(stat_ctx, (void *)ent, us);
            s32 b_evp = FUN_020b5f5c(stat_ctx, eq_arm, -1);
            s32 n_evp = FUN_020b5f5c(stat_ctx, (void *)ent, us);
            s32 b_mst = FUN_020b5d54(stat_ctx, eq_weap, -1);
            s32 n_mst = FUN_020b5d54(stat_ctx, (void *)ent, us);
            if (n_atp != b_atp) sub_add_stat_cmp(out, "ATP", n_atp, n_atp - b_atp);
            if (n_ata != b_ata) sub_add_stat_cmp(out, "ATA", n_ata, n_ata - b_ata);
            if (n_dfp != b_dfp) sub_add_stat_cmp(out, "DFP", n_dfp, n_dfp - b_dfp);
            if (n_evp != b_evp) sub_add_stat_cmp(out, "EVP", n_evp, n_evp - b_evp);
            if (n_mst != b_mst) sub_add_stat_cmp(out, "MST", n_mst, n_mst - b_mst);
        } else if (ent[0] == 3u && FUN_02084900(ent) != 0) {
            char qb[16];
            sub_app_int(qb, 16, 0, (s32)FUN_020849d4(ent));
            sub_add_stat(out, "Carrying", qb, 0);
        }
    }
}

static int sub_bag_idx_equipped(u8 *sm, s32 bag_idx) {
    if (!sm || bag_idx < 0 || FUN_02087138(sm) == 0) return 0;
    if (bag_idx == FUN_020b077c(sm) || bag_idx == FUN_020b07f4(sm) || bag_idx == FUN_020b086c(sm)) return 1;
    for (u32 u = 0; u < 4u; u++) {
        if (bag_idx == FUN_020b08e4(sm, u)) return 1;
    }
    return 0;
}

extern u32   FUN_020afdf4(u32);
extern u32   FUN_020afe00(u32);
extern int   FUN_020b7030(void *, int);
extern void *FUN_02084778(int, int);
extern void *FUN_0208f068(void);
extern void *FUN_0208efa8(void *, int, int, int);
extern void *FUN_02077930(void);
extern u32   FUN_02077d98(void *);
extern s32   FUN_overlay_4__021273d4(u8 *, s32);
extern s32   FUN_overlay_4__0212740c(u8 *, s32);

static void sub_split_first_line(const char *src, char *line1, int cap1, char *rest, int cap2) {
    int i = 0;
    if (line1 && cap1 > 0) line1[0] = '\0';
    if (rest  && cap2 > 0) rest[0]  = '\0';
    if (!src) return;
    while (src[i] && src[i] != 1 && src[i] != '\n' && src[i] != '\r') i++;
    {
        char tmp[128];
        int n = (i < 127) ? i : 127;
        int k;
        for (k = 0; k < n; k++) tmp[k] = src[k];
        tmp[n] = '\0';
        sub_copy_clean(line1, cap1, tmp);
    }
    while (src[i] == '\r' || src[i] == '\n') i++;
    if (src[i] && src[i] != 1) {
        sub_copy_clean(rest, cap2, src + i);
    }
}

static void sub_fill_icon_cell(PszSubIconCell *cell, s32 act_id, int known) {
    if (!cell) return;
    cell->act_id = (int16_t)act_id;
    cell->known  = (uint8_t)(known ? 1 : 0);
    cell->is_del = (uint8_t)((act_id == 0x2a || act_id == 0x2b) ? 1 : 0);
    if (known && act_id >= 0 && act_id <= 43) {
        u32 bank = FUN_020afdf4((u32)act_id);
        u32 spr  = FUN_020afe00((u32)act_id);
        cell->icon_bank = (bank <= 1u) ? (uint8_t)bank : 255u;
        cell->icon_spr  = (uint8_t)spr;
    } else {
        cell->icon_bank = 255u;
        cell->icon_spr  = 0u;
    }
}

static const char *sub_tech_spr_label(u16 spr) {
    switch (spr) {
    case 6:  return "HP Restore";
    case 7:  return "Fire";
    case 8:  return "Ice";
    case 9:  return "Thunder";
    case 10: return "Light";
    case 11: return "Dark";
    case 12: return "Status Heal";
    case 13: return "ATP & MST Up";
    case 14: return "DFP & Resist Up";
    case 15: return "ATP & MST Down";
    case 16: return "DFP & Resist Down";
    default: return "Technique";
    }
}

static int sub_count_learned_techs(void *pl, const u8 *tbl, int cnt) {
    int n = 0, i;
    if (!pl || !tbl) return 0;
    for (i = 0; i < cnt; i++) {
        s32 tidx = *(const s32 *)(tbl + i * 20 + 16);
        if (FUN_020b7030((u8 *)pl + 0x20, tidx) > 0) n++;
    }
    return n;
}

extern void FUN_020ac684(void *, int);
extern void FUN_020ac6fc(void *);
extern u32  FUN_02098d84(const void *);
extern int  FUN_0203ae60(void *);

static void qm_fill_weapon_entry(PszQuickWeaponEntry *e, const u8 *item, s32 bag_slot, int is_equipped) {
    char nbuf[40];
    e->bag_slot  = bag_slot;
    e->equipped  = is_equipped ? 1 : 0;
    e->icon_bank = 255u;
    e->icon_spr  = 0u;
    e->grind     = (u8)(((*(const u32 *)(item + 4)) >> 25) & 0x7fu);
    e->rarity    = (u8)sub_item_rarity(item);
    e->name[0]   = '\0';

    if (FUN_0208b6b0((void *)0, (void *)item) == 1) {
        int ic = FUN_0208b670((void *)0, (void *)item);
        if (ic >= 56 && ic <= 59) {
            e->icon_bank = 1u;
            e->icon_spr  = (u8)(ic - 56);
        }
    } else {
        u8 hdr[4];
        hdr[0] = item[0]; hdr[1] = item[1]; hdr[2] = item[2]; hdr[3] = item[3];
        int ic = FUN_0208b604((void *)0, hdr);
        if (ic >= 0x20 && ic <= 0x28) {
            e->icon_bank = 0u;
            e->icon_spr  = (u8)(ic - 0x20);
        }
    }

    nbuf[0] = '\0';
    if (FUN_0209ca8c(nbuf, item) == 1) {
        sub_copy_clean(e->name, (int)sizeof(e->name), nbuf);
    }
    if (!e->name[0]) {
        sub_copy_clean(e->name, (int)sizeof(e->name), "Weapon");
    }
}

__attribute__((export_name("psz_port_query_quick_weapons")))
u32 psz_port_query_quick_weapons(void) {
    PszQuickWeaponState *out = &g_psz_quick_weapons;
    u8 *gsm = (u8 *)FUN_0200d16c();
    s32 gs = gsm ? *(s32 *)(gsm + 12) : -1;
    s32 *hm = (gs == 1) ? (s32 *)FUN_02072af0() : (s32 *)0;
    s32 hud_id = hm ? hm[2] : -1;
    u8 *sm = (u8 *)FUN_02086e3c();
    void *pl = DAT_02108d04;
    int i, j;

    for (i = 0; i < (int)sizeof(*out); i++) ((u8 *)out)[i] = 0;
    out->equipped_slot = -1;
    for (i = 0; i < PSZ_QUICK_MAX_WEAPONS; i++) {
        out->entries[i].bag_slot = -1;
        out->entries[i].icon_bank = 255u;
    }

    if (gs != 1 || hud_id != 0 || !sm || !pl || FUN_0203ae60(pl)) {
        return (u32)(unsigned long)out;
    }

    out->can_open = 1;
    s32 eq_slot = FUN_020b077c(sm);
    out->equipped_slot = eq_slot;

    /* Collect non-equipped class-legal weapons first (sorted by retail item key) */
    u32 keys[PSZ_QUICK_MAX_WEAPONS];
    int count = 0;
    for (i = 0; i < 80 && count < PSZ_QUICK_MAX_WEAPONS - 1; i++) {
        if (i == eq_slot) continue;
        const u8 *item = (const u8 *)FUN_020b00ac(sm + 0x10, i);
        if (!item || FUN_0203a1fc(item) != 0) continue;
        if (item[0] != 0u || item[1] == 0x11u) continue;
        if (FUN_0208b99c((void *)0, (void *)item) != 1) continue;
        qm_fill_weapon_entry(&out->entries[count], item, i, 0);
        {
            u8 hdr[4];
            hdr[0] = item[0]; hdr[1] = item[1]; hdr[2] = item[2]; hdr[3] = item[3];
            keys[count] = FUN_02098d84(hdr);
        }
        count++;
    }
    /* Insertion sort non-equipped weapons by retail key (tie-break by bag slot) */
    for (i = 1; i < count; i++) {
        PszQuickWeaponEntry tmp = out->entries[i];
        u32 tk = keys[i];
        j = i - 1;
        while (j >= 0 && (keys[j] > tk || (keys[j] == tk && out->entries[j].bag_slot > tmp.bag_slot))) {
            out->entries[j + 1] = out->entries[j];
            keys[j + 1] = keys[j];
            j--;
        }
        out->entries[j + 1] = tmp;
        keys[j + 1] = tk;
    }

    /* Append currently equipped weapon LAST (matches psz-godot: cursor 0 swaps fast, last unequips!) */
    if (eq_slot >= 0 && eq_slot < 80 && count < PSZ_QUICK_MAX_WEAPONS) {
        const u8 *eq_item = (const u8 *)FUN_020b00ac(sm + 0x10, eq_slot);
        if (eq_item && FUN_0203a1fc(eq_item) == 0 && eq_item[0] == 0u && eq_item[1] != 0x11u) {
            qm_fill_weapon_entry(&out->entries[count], eq_item, eq_slot, 1);
            sub_copy_clean(out->equipped_name, (int)sizeof(out->equipped_name), out->entries[count].name);
            count++;
        }
    }
    out->count = count;
    return (u32)(unsigned long)out;
}

__attribute__((export_name("psz_port_quick_equip_weapon")))
s32 psz_port_quick_equip_weapon(s32 bag_slot) {
    u8 *gsm = (u8 *)FUN_0200d16c();
    s32 gs = gsm ? *(s32 *)(gsm + 12) : -1;
    s32 *hm = (gs == 1) ? (s32 *)FUN_02072af0() : (s32 *)0;
    s32 hud_id = hm ? hm[2] : -1;
    u8 *sm = (u8 *)FUN_02086e3c();
    void *pl = DAT_02108d04;

    if (gs != 1 || hud_id != 0 || !sm || !pl || FUN_0203ae60(pl)) {
        FUN_020c193c(0, 5, 0, 0, -1);
        return 0;
    }
    s32 eq_slot = FUN_020b077c(sm);
    if (bag_slot < 0 || bag_slot == eq_slot) {
        FUN_020ac6fc(pl);
        FUN_020c193c(0, 0, 0, 0, -1);
        return 1;
    }
    if (bag_slot >= 80) {
        FUN_020c193c(0, 5, 0, 0, -1);
        return 0;
    }
    {
        const u8 *item = (const u8 *)FUN_020b00ac(sm + 0x10, bag_slot);
        if (!item || FUN_0203a1fc(item) != 0 || item[0] != 0u || item[1] == 0x11u ||
            FUN_0208b99c((void *)0, (void *)item) != 1) {
            FUN_020c193c(0, 5, 0, 0, -1);
            return 0;
        }
        FUN_020ac684(pl, bag_slot);
        FUN_020c193c(0, 0, 0, 0, -1);
        return 1;
    }
}

__attribute__((export_name("psz_port_play_ui_sfx")))
void psz_port_play_ui_sfx(s32 sfx_id) {
    FUN_020c193c(0, sfx_id, 0, 0, -1);
}

__attribute__((export_name("psz_port_query_submenu_ui")))
u32 psz_port_query_submenu_ui(void) {
    PszSubmenuUiState *out = &g_psz_sub_ui;
    u8 *gsm = (u8 *)FUN_0200d16c();
    s32 gs = gsm ? *(s32 *)(gsm + 12) : -1;
    s32 *hm = (gs == 1) ? (s32 *)FUN_02072af0() : (s32 *)0;
    s32 hud_id = hm ? hm[2] : -1;
    u8 *sm = (u8 *)FUN_02086e3c();
    void *pl = DAT_02108d04;
    void *stat_ctx = pl ? ((u8 *)pl + 0x20) : (void *)0;
    int i;

    for (i = 0; i < (int)sizeof(*out); i++) ((u8 *)out)[i] = 0;
    for (i = 0; i < PSZ_SUB_MAX_ROWS; i++) out->rows[i].icon_bank = 255u;
    for (i = 0; i < 6; i++) out->pal_equipped[i].icon_bank = 255u;
    for (i = 0; i < PSZ_PAL_MAX_LIST; i++) out->pal_list[i].icon_bank = 255u;
    out->pal_detail_icon.icon_bank = 255u;
    out->tech_icon_norm.icon_bank  = 255u;
    out->tech_icon_chg.icon_bank   = 255u;

    if (gs != 1) return (u32)(unsigned long)out;
    if (hud_id != 3 && hud_id != 4 && hud_id != 5 && hud_id != 6 && hud_id != 11 && hud_id != 12) {
        return (u32)(unsigned long)out;
    }

    out->hud_id = hud_id;
    if (sm && FUN_02087138(sm) != 0) {
        out->bag_used = (s32)FUN_020b0494(sm + 0x10);
        out->bag_cap  = (s32)*(s16 *)(sm + 0x18);
    }

    /* ---- HUD[3]: ACTION PALETTE ---- */
    if (hud_id == 3) {
        u8 *self = *(u8 **)(g_ov004_mem + (0x02197ed0u - 0x0211e640u));
        const s32 *tbl;
        s32 st, total, sel_slot, cur;
        if (!self) return (u32)(unsigned long)out;
        tbl = (const s32 *)(*(void **)self);
        st = *(s32 *)(self + 0x08);
        if (!tbl || st < 1 || st >= 5) return (u32)(unsigned long)out;

        total = *(s32 *)(self + 0x04);
        if (total < 0) total = 0;
        if (total > PSZ_PAL_MAX_LIST) total = PSZ_PAL_MAX_LIST;

        sel_slot = *(s32 *)(self + 0x1c);
        cur      = *(s32 *)(self + 0x18);

        out->active    = 1;
        out->sub_state = st;
        sub_copy_clean(out->title, 32, "Action Palette");
        sub_copy_clean(out->list_title, 32, "Action List");

        out->pal_in_list     = (sel_slot >= 0) ? 1 : 0;
        out->pal_slot_cur    = (sel_slot >= 0) ? sel_slot : cur;
        if (out->pal_slot_cur < 0) out->pal_slot_cur = 0;
        if (out->pal_slot_cur > 5) out->pal_slot_cur = 5;
        out->pal_list_cur    = (sel_slot >= 0) ? cur : *(s32 *)(self + 0x28);
        if (out->pal_list_cur < 0) out->pal_list_cur = 0;
        if (total > 0 && out->pal_list_cur >= total) out->pal_list_cur = total - 1;
        out->pal_list_scroll = (sel_slot >= 0) ? *(s32 *)(self + 0x40) : *(s32 *)(self + 0x34);
        if (out->pal_list_scroll < 0) out->pal_list_scroll = 0;
        out->pal_list_count  = total;

        for (i = 0; i < 6; i++) {
            s32 act = *(s32 *)(self + 0x44 + i * 4);
            if (act != -1 && act != 0x2a && act != 0x2b) {
                sub_fill_icon_cell(&out->pal_equipped[i], act, 1);
            } else {
                sub_fill_icon_cell(&out->pal_equipped[i], -1, 0);
            }
        }
        for (i = 0; i < total; i++) {
            s32 act = tbl[i * 2];
            s32 is_tech = tbl[i * 2 + 1];
            int known = 1;
            if (is_tech == 1) {
                s32 tidx = FUN_overlay_4__0212740c(self, act);
                known = (pl && FUN_020b7030((u8 *)pl + 0x20, tidx) > 0) ? 1 : 0;
            }
            sub_fill_icon_cell(&out->pal_list[i], act, known);
        }

        /* Populate right Detail Card for currently highlighted slot or list action */
        {
            s32 hl_act = -1;
            int hl_known = 0;
            void *tm = FUN_0208f068();
            s32 lang = (s32)FUN_02077d98(FUN_02077930());
            const char *slot_pos = (out->pal_slot_cur % 3 == 0) ? "Left"
                                 : (out->pal_slot_cur % 3 == 1) ? "Center" : "Right";
            char sbuf[24];
            {
                int sp = sub_app_str(sbuf, 24, 0, (out->pal_slot_cur < 3) ? "Set 1 - " : "Set 2 - ");
                sub_app_str(sbuf, 24, sp, slot_pos);
            }

            out->detail_valid = 1;
            if (out->pal_in_list) {
                if (out->pal_list_cur >= 0 && out->pal_list_cur < total) {
                    hl_act   = out->pal_list[out->pal_list_cur].act_id;
                    hl_known = out->pal_list[out->pal_list_cur].known;
                    out->pal_detail_icon = out->pal_list[out->pal_list_cur];
                }
            } else {
                hl_act   = out->pal_equipped[out->pal_slot_cur].act_id;
                hl_known = out->pal_equipped[out->pal_slot_cur].known;
                out->pal_detail_icon = out->pal_equipped[out->pal_slot_cur];
            }

            if (hl_act == -1) {
                sub_copy_clean(out->detail_name, 36, "Empty Slot");
                sub_copy_clean(out->detail_subtitle, 36, sbuf);
                sub_copy_clean(out->detail_desc, 144,
                               "No action assigned to this slot. Press Select to choose an action.");
            } else if (!hl_known) {
                const char *unk = tm ? (const char *)FUN_0208efa8(tm, lang, 3, 1) : (const char *)0;
                sub_copy_clean(out->detail_name, 36, "Unlearned Technique");
                sub_copy_clean(out->detail_subtitle, 36, "Technique");
                sub_copy_clean(out->detail_desc, 144,
                               (unk && unk[0]) ? unk : "You have not learned this technique yet.");
            } else {
                s32 txt_id = FUN_overlay_4__021273d4(self, hl_act);
                const char *raw = tm ? (const char *)FUN_0208efa8(tm, lang, 1, txt_id) : (const char *)0;
                s32 tidx = FUN_overlay_4__0212740c(self, hl_act);
                if (raw && raw[0]) {
                    sub_split_first_line(raw, out->detail_name, 36, out->detail_desc, 144);
                } else {
                    sub_copy_clean(out->detail_name, 36, "Action");
                }
                if (tidx >= 0) {
                    s32 lv = pl ? FUN_020b7030((u8 *)pl + 0x20, tidx) : 0;
                    sub_copy_clean(out->detail_subtitle, 36, "Technique");
                    if (lv > 0) {
                        u8 *trow = (u8 *)FUN_02084778(tidx, lv);
                        char lbuf[16]; int lp = sub_app_str(lbuf, 16, 0, "Lv ");
                        sub_app_int(lbuf, 16, lp, lv);
                        sub_add_stat(out, "Technique Lv", lbuf, 0);
                        if (trow) {
                            char p1[16], p2[16];
                            sub_app_int(p1, 16, 0, (s32)trow[1]);
                            sub_app_int(p2, 16, 0, (s32)trow[7]);
                            sub_add_stat(out, "PP Use", p1, 0);
                            sub_add_stat(out, "Charged PP", p2, 0);
                        }
                    }
                } else if (hl_act == 1 || hl_act == 2 || hl_act == 4) {
                    sub_copy_clean(out->detail_subtitle, 36, "Basic Action");
                } else if (hl_act >= 27 && hl_act <= 37) {
                    sub_copy_clean(out->detail_subtitle, 36, "Consumable Item");
                } else if (hl_act >= 38 && hl_act <= 41) {
                    sub_copy_clean(out->detail_subtitle, 36, "CAST Trap");
                } else if (hl_act == 42 || hl_act == 43) {
                    sub_copy_clean(out->detail_subtitle, 36, "Palette Utility");
                } else {
                    sub_copy_clean(out->detail_subtitle, 36, "Action");
                }
            }
            sub_add_stat(out, out->pal_in_list ? "Editing Slot" : "Palette Slot", sbuf, 0);
        }
        return (u32)(unsigned long)out;
    }

    /* ---- HUD[4]: ITEMS ---- */
    if (hud_id == 4) {
        u8 *self = *(u8 **)(g_ov004_mem + (0x02195f8cu - 0x0211e640u));
        if (!self || (*(u32 *)(self + 0xbc) & 1u) == 0u) return (u32)(unsigned long)out;
        s32 st = *(s32 *)(self + 0);
        if (st < 2) return (u32)(unsigned long)out;
        out->active = 1;
        out->sub_state = st;
        sub_copy_clean(out->title, (int)sizeof(out->title), "Items");

        if (st == 10) {
            /* Grinder Target Selection */
            s32 cnt = *(s32 *)(self + 0x90);
            s32 sel = *(s32 *)(self + 0x34);
            if (cnt < 0) cnt = 0;
            if (sel < 0) sel = 0;
            if (cnt > 0 && sel >= cnt) sel = cnt - 1;
            sub_copy_clean(out->list_title, (int)sizeof(out->list_title), "Grind Equipment");
            out->item_count = cnt;
            out->sel = sel;
            s32 base = (sel >= PSZ_SUB_MAX_ROWS) ? (sel - PSZ_SUB_MAX_ROWS + 1) : 0;
            out->row_base = base;
            out->row_count = (cnt - base > PSZ_SUB_MAX_ROWS) ? PSZ_SUB_MAX_ROWS : (cnt - base);
            for (i = 0; i < out->row_count; i++) {
                u8 *ent = g_ov004_mem + (0x02195f90u - 0x0211e640u) + (base + i) * 0x14;
                PszSubmenuRow *r = &out->rows[i];
                char nb[36]; nb[0] = '\0';
                if (FUN_0209ca8c(nb, ent) == 1) sub_copy_clean(r->name, (int)sizeof(r->name), nb);
                r->category = ent[0];
                s32 bidx = *(s32 *)(ent + 0x10);
                r->equipped = (u8)sub_bag_idx_equipped(sm, bidx);
                sub_fill_row_item_icon(r, ent, r->equipped, 0);
                u32 grind = ((*(const u32 *)(ent + 4)) >> 25) & 0x7fu;
                if (grind > 0u) {
                    int p = sub_app_str(r->right_tag, 16, 0, "+");
                    sub_app_int(r->right_tag, 16, p, (s32)grind);
                }
            }
            if (cnt > 0) {
                u8 *sel_ent = g_ov004_mem + (0x02195f90u - 0x0211e640u) + sel * 0x14;
                sub_fill_item_detail(out, sel_ent, sm, stat_ctx, -1);
            }
        } else {
            static const char *const kTabs[4] = { "Usable", "Weapon", "Armor", "Special" };
            s32 grp = *(s32 *)(self + 0x64);
            if (grp < 0 || grp > 3) grp = 0;
            s32 cnt = (s32)((s16 *)(self + 132))[grp];
            s32 sel = *(s32 *)(self + 0x38 + grp * 4);
            if (cnt < 0) cnt = 0;
            if (sel < 0) sel = 0;
            if (cnt > 0 && sel >= cnt) sel = cnt - 1;

            sub_copy_clean(out->list_title, (int)sizeof(out->list_title), "Item Pack");
            out->tab_count = 4;
            out->active_tab = grp;
            for (i = 0; i < 4; i++) sub_copy_clean(out->tab_labels[i], 16, kTabs[i]);
            out->item_count = cnt;
            out->sel = sel;
            s32 base = (sel >= PSZ_SUB_MAX_ROWS) ? (sel - PSZ_SUB_MAX_ROWS + 1) : 0;
            out->row_base = base;
            out->row_count = (cnt - base > PSZ_SUB_MAX_ROWS) ? PSZ_SUB_MAX_ROWS : (cnt - base);

            u8 *tab_ptr = g_ov004_mem + (0x021965d0u - 0x0211e640u) + grp * 0x640;
            for (i = 0; i < out->row_count; i++) {
                u8 *ent = tab_ptr + (base + i) * 0x14;
                PszSubmenuRow *r = &out->rows[i];
                char nb[36]; nb[0] = '\0';
                if (FUN_0209ca8c(nb, ent) == 1) sub_copy_clean(r->name, (int)sizeof(r->name), nb);
                r->category = ent[0];
                s32 bidx = *(s32 *)(ent + 0x10);
                r->equipped = (u8)sub_bag_idx_equipped(sm, bidx);
                sub_fill_row_item_icon(r, ent, r->equipped, 1);
                if (FUN_02084900(ent) != 0) {
                    int p = sub_app_str(r->right_tag, 16, 0, "x");
                    sub_app_int(r->right_tag, 16, p, (s32)FUN_020849d4(ent));
                } else if (ent[0] == 0u && ent[1] == 0x11u) {
                    int p = sub_app_str(r->right_tag, 16, 0, "Lv ");
                    sub_app_int(r->right_tag, 16, p, FUN_0208a094(ent));
                } else if (ent[0] == 0u || ent[0] == 1u) {
                    u32 grind = ((*(const u32 *)(ent + 4)) >> 25) & 0x7fu;
                    if (grind > 0u) {
                        int p = sub_app_str(r->right_tag, 16, 0, "+");
                        sub_app_int(r->right_tag, 16, p, (s32)grind);
                    }
                }
            }
            if (cnt > 0) {
                u8 *sel_ent = tab_ptr + sel * 0x14;
                sub_fill_item_detail(out, sel_ent, sm, stat_ctx, -1);

                if (st == 7) {
                    s32 pcnt = *(s32 *)(self + 0x78);
                    s32 pcur = *(s32 *)(self + 0x74);
                    if (pcnt < 1) pcnt = 1;
                    if (pcnt > 2) pcnt = 2;
                    if (pcur < 0) pcur = 0;
                    if (pcur >= pcnt) pcur = pcnt - 1;
                    out->popup_mode = 1;
                    out->popup_count = pcnt;
                    out->popup_cursor = pcur;
                    sub_copy_clean(out->popup_title, 32, "Action");
                    for (i = 0; i < pcnt; i++) {
                        s32 cmd = *(s32 *)(self + 0x6c + i * 4);
                        const char *cl = "Action";
                        int en = 1;
                        if (cmd == 0) { cl = "Use"; en = 1; }
                        else if (cmd == 1) { cl = "Use"; en = 0; }
                        else if (cmd == 2) { cl = "Equip"; en = 1; }
                        else if (cmd == 3) { cl = "Equip"; en = 0; }
                        else if (cmd == 4) { cl = "Unequip"; en = 1; }
                        else if (cmd == 5) { cl = "Unequip"; en = 0; }
                        else if (cmd == 6) { cl = "Drop"; en = 1; }
                        sub_copy_clean(out->popup_labels[i], 24, cl);
                        out->popup_enabled[i] = en;
                    }
                } else if (st == 9) {
                    out->popup_mode = 2;
                    sub_copy_clean(out->popup_title, 32, "Drop Quantity");
                    out->popup_qty = *(s32 *)(self + 0x80);
                    out->popup_step = *(s32 *)(self + 0x7c);
                    out->popup_max_qty = (s32)FUN_020849d4(sel_ent);
                    if (out->popup_max_qty < 1) out->popup_max_qty = 1;
                }
            }
        }
        return (u32)(unsigned long)out;
    }

    /* ---- HUD[5]: EQUIP ---- */
    if (hud_id == 5) {
        u8 *self = *(u8 **)(g_ov004_mem + (0x021952f0u - 0x0211e640u));
        if (!self) return (u32)(unsigned long)out;
        s32 st = *(s32 *)(self + 0xd0);
        if (st < 2) return (u32)(unsigned long)out;
        out->active = 1;
        out->sub_state = st;
        sub_copy_clean(out->title, (int)sizeof(out->title), "Equip");

        if (st == 4) {
            /* Candidate Equipment List */
            s32 slot_cur = *(s32 *)(self + 0xdc);
            u32 kind = *(u32 *)(self + slot_cur * 0x1c + 0x14);
            const char *lt = (kind == 0u) ? "Select Weapon"
                           : (kind == 1u) ? "Select Armor"
                           : (kind == 6u) ? "Select Mag" : "Select Unit";
            int cmp_u = (kind >= 2u && kind <= 5u) ? (int)(kind - 2u) : -1;
            s32 cnt = *(s32 *)(self + 0xf4);
            s32 sel = *(s32 *)(self + 0xe0);
            if (cnt < 0) cnt = 0;
            if (sel < 0) sel = 0;
            if (cnt > 0 && sel >= cnt) sel = cnt - 1;
            sub_copy_clean(out->list_title, 32, lt);
            out->item_count = cnt;
            out->sel = sel;
            s32 base = (sel >= PSZ_SUB_MAX_ROWS) ? (sel - PSZ_SUB_MAX_ROWS + 1) : 0;
            out->row_base = base;
            out->row_count = (cnt - base > PSZ_SUB_MAX_ROWS) ? PSZ_SUB_MAX_ROWS : (cnt - base);
            u8 *cand_base = g_ov004_mem + (0x02195304u - 0x0211e640u);
            for (i = 0; i < out->row_count; i++) {
                u8 *ent = cand_base + (base + i) * 0x28;
                PszSubmenuRow *r = &out->rows[i];
                if (*(s32 *)(ent + 0x24) == 1) {
                    sub_copy_clean(r->name, 32, "Unequip");
                    sub_copy_clean(r->right_tag, 16, "Remove");
                    r->is_special = 1;
                } else {
                    char nb[36]; nb[0] = '\0';
                    if (FUN_0209ca8c(nb, ent) == 1) sub_copy_clean(r->name, 32, nb);
                    r->category = ent[0];
                    sub_fill_row_item_icon(r, ent, 0, 1);
                    if (ent[0] == 0u && ent[1] == 0x11u) {
                        int p = sub_app_str(r->right_tag, 16, 0, "Lv ");
                        sub_app_int(r->right_tag, 16, p, FUN_0208a094(ent));
                    } else if (ent[0] == 0u || ent[0] == 1u) {
                        u32 grind = ((*(const u32 *)(ent + 4)) >> 25) & 0x7fu;
                        if (grind > 0u) {
                            int p = sub_app_str(r->right_tag, 16, 0, "+");
                            sub_app_int(r->right_tag, 16, p, (s32)grind);
                        }
                    }
                }
            }
            if (cnt > 0) {
                u8 *sel_ent = cand_base + sel * 0x28;
                if (*(s32 *)(sel_ent + 0x24) == 1) {
                    out->detail_valid = 1;
                    sub_copy_clean(out->detail_name, 36, "Unequip Slot");
                    sub_copy_clean(out->detail_subtitle, 36, "Remove Current Equipment");
                    sub_copy_clean(out->detail_desc, 144, "Unequip the item currently worn in this slot.");
                } else {
                    sub_fill_item_detail(out, sel_ent, sm, stat_ctx, cmp_u);
                }
            }
        } else {
            /* Current Equipment Slots (state 2 / 6) */
            s32 cnt = *(s32 *)(self + 0xf4);
            s32 sel = *(s32 *)(self + 0xdc);
            if (cnt < 0) cnt = 0;
            if (cnt > 7) cnt = 7;
            if (sel < 0) sel = 0;
            if (cnt > 0 && sel >= cnt) sel = cnt - 1;
            sub_copy_clean(out->list_title, 32, "Current Equipment");
            out->item_count = cnt;
            out->sel = sel;
            out->row_base = 0;
            out->row_count = cnt;
            for (i = 0; i < cnt; i++) {
                u8 *ent = self + 4 + i * 0x1c;
                u32 kind = *(u32 *)(ent + 0x10);
                const char *sk = (kind == 0u) ? "Weapon"
                               : (kind == 1u) ? "Armor"
                               : (kind == 6u) ? "Mag" : "Unit";
                PszSubmenuRow *r = &out->rows[i];
                if (FUN_0203a1fc(ent) == 0) {
                    char nb[36]; nb[0] = '\0';
                    if (FUN_0209ca8c(nb, ent) == 1) sub_copy_clean(r->name, 32, nb);
                    r->category = ent[0];
                    r->equipped = 1;
                    sub_fill_row_item_icon(r, ent, 1, 0);
                    sub_copy_clean(r->right_tag, 16, sk);
                } else {
                    /* Match retail FUN_overlay_4__0212452c: empty slots still show slot category icon! */
                    u8 synth[16];
                    int k;
                    for (k = 0; k < 16; k++) synth[k] = 0u;
                    if (kind == 0u)      { synth[0] = 0u; synth[1] = 1u; }
                    else if (kind == 1u) { synth[0] = 1u; }
                    else if (kind == 6u) { synth[0] = 0u; synth[1] = 0x11u; }
                    else                 { synth[0] = 2u; }
                    sub_copy_clean(r->name, 32, "---");
                    sub_copy_clean(r->right_tag, 16, sk);
                    sub_fill_row_item_icon(r, synth, 0, 0);
                    r->dim = 1;
                }
            }
            if (cnt > 0) {
                u8 *sel_ent = self + 4 + sel * 0x1c;
                u32 kind = *(u32 *)(sel_ent + 0x10);
                int cmp_u = (kind >= 2u && kind <= 5u) ? (int)(kind - 2u) : -1;
                if (FUN_0203a1fc(sel_ent) == 0) {
                    sub_fill_item_detail(out, sel_ent, sm, stat_ctx, cmp_u);
                } else {
                    out->detail_valid = 1;
                    sub_copy_clean(out->detail_name, 36, "Empty Slot");
                    sub_copy_clean(out->detail_desc, 144, "Select to equip an item from your pack.");
                }
            }
        }
        return (u32)(unsigned long)out;
    }

    /* ---- HUD[6]: MAGS ---- */
    if (hud_id == 6) {
        u8 *self = *(u8 **)(g_ov004_mem + (0x02192d64u - 0x0211e640u));
        if (!self) return (u32)(unsigned long)out;
        s32 st = *(s32 *)(self + 0x18);
        if (st < 2) return (u32)(unsigned long)out;
        out->active = 1;
        out->sub_state = st;
        sub_copy_clean(out->title, (int)sizeof(out->title), "Mags");

        if (st == 6 || st == 8) {
            /* Feed Item Selection (4 tabs) */
            static const char *const kTabs[4] = { "Usable", "Weapon", "Armor", "Special" };
            s32 tab = *(s32 *)(self + 0x5c);
            if (tab < 0 || tab > 3) tab = 0;
            s32 cnt = *(s32 *)(self + 0x24 + tab * 4);
            s32 sel = *(s32 *)(self + 0x34 + tab * 4);
            if (cnt < 0) cnt = 0;
            if (sel < 0) sel = 0;
            if (cnt > 0 && sel >= cnt) sel = cnt - 1;
            sub_copy_clean(out->list_title, 32, "Feed Mag");
            out->tab_count = 4;
            out->active_tab = tab;
            for (i = 0; i < 4; i++) sub_copy_clean(out->tab_labels[i], 16, kTabs[i]);
            out->item_count = cnt;
            out->sel = sel;
            s32 base = (sel >= PSZ_SUB_MAX_ROWS) ? (sel - PSZ_SUB_MAX_ROWS + 1) : 0;
            out->row_base = base;
            out->row_count = (cnt - base > PSZ_SUB_MAX_ROWS) ? PSZ_SUB_MAX_ROWS : (cnt - base);
            u8 *tab_base = g_ov004_mem + (0x021934e8u - 0x0211e640u) + tab * 0x780;
            for (i = 0; i < out->row_count; i++) {
                u8 *ent = tab_base + (base + i) * 0x18;
                PszSubmenuRow *r = &out->rows[i];
                char nb[36]; nb[0] = '\0';
                if (FUN_0209ca8c(nb, ent) == 1) sub_copy_clean(r->name, 32, nb);
                r->category = ent[0];
                r->dim = (*(s32 *)(ent + 0x14) == 1) ? 1u : 0u;
                sub_fill_row_item_icon(r, ent, r->dim, 0);
                if (FUN_02084900(ent) != 0) {
                    int p = sub_app_str(r->right_tag, 16, 0, "x");
                    sub_app_int(r->right_tag, 16, p, (s32)FUN_020849d4(ent));
                }
            }
            /* Show active Mag's stats + feed preview deltas + hovered item's authentic description! */
            out->detail_valid = 1;
            {
                char mnb[36]; mnb[0] = '\0';
                if (FUN_0209ca8c(mnb, self) == 1) sub_copy_clean(out->detail_name, 36, mnb);
                sub_copy_clean(out->detail_subtitle, 36, "Feed Preview");
                u8 *feed_ent = (cnt > 0) ? (tab_base + sel * 0x18) : (u8 *)0;
                if (feed_ent) {
                    const char *idsc = (const char *)FUN_0209e0b0(feed_ent);
                    if (idsc && idsc[0]) {
                        sub_copy_clean(out->detail_desc, 144, idsc);
                    } else {
                        char fnb[36]; fnb[0] = '\0';
                        if (FUN_0209ca8c(fnb, feed_ent) == 1) {
                            int p = sub_app_str(out->detail_desc, 144, 0, "Feed: ");
                            sub_app_str(out->detail_desc, 144, p, fnb);
                        }
                    }
                }
                sub_fill_mag_stats(out, self, feed_ent);
            }
        } else {
            /* Select Mag List (state 2, 3, 4, 7) */
            s32 cnt = *(s32 *)(self + 0x20);
            s32 sel = *(s32 *)(self + 0x54);
            if (cnt < 0) cnt = 0;
            if (sel < 0) sel = 0;
            if (cnt > 0 && sel >= cnt) sel = cnt - 1;
            sub_copy_clean(out->list_title, 32, "Select Mag");
            out->item_count = cnt;
            out->sel = sel;
            s32 base = (sel >= PSZ_SUB_MAX_ROWS) ? (sel - PSZ_SUB_MAX_ROWS + 1) : 0;
            out->row_base = base;
            out->row_count = (cnt - base > PSZ_SUB_MAX_ROWS) ? PSZ_SUB_MAX_ROWS : (cnt - base);
            u8 *mags_base = g_ov004_mem + (0x02192d68u - 0x0211e640u);
            for (i = 0; i < out->row_count; i++) {
                u8 *ent = mags_base + (base + i) * 0x18;
                PszSubmenuRow *r = &out->rows[i];
                char nb[36]; nb[0] = '\0';
                if (FUN_0209ca8c(nb, ent) == 1) sub_copy_clean(r->name, 32, nb);
                r->equipped = (*(s32 *)(ent + 0x14) != 0) ? 1u : 0u;
                sub_fill_row_item_icon(r, ent, r->equipped, 0);
                int p = sub_app_str(r->right_tag, 16, 0, "Lv ");
                sub_app_int(r->right_tag, 16, p, FUN_0208a094(ent));
            }
            if (cnt > 0) {
                u8 *sel_mag = mags_base + sel * 0x18;
                out->detail_valid = 1;
                out->detail_rarity = sub_item_rarity(sel_mag);
                char mnb[36]; mnb[0] = '\0';
                if (FUN_0209ca8c(mnb, sel_mag) == 1) sub_copy_clean(out->detail_name, 36, mnb);
                sub_copy_clean(out->detail_subtitle, 36, (*(s32 *)(sel_mag + 0x14) != 0) ? "Mag  (Equipped)" : "Mag");
                {
                    const char *d = (const char *)FUN_0209e0b0(sel_mag);
                    sub_copy_clean(out->detail_desc, 144, d ? d : "");
                }
                sub_fill_mag_stats(out, sel_mag, (const u8 *)0);
            }
            if (st == 4) {
                out->popup_mode = 1;
                out->popup_count = 2;
                out->popup_cursor = *(s32 *)(self + 0x60);
                if (out->popup_cursor < 0 || out->popup_cursor > 1) out->popup_cursor = 0;
                sub_copy_clean(out->popup_title, 32, "Mag Action");
                sub_copy_clean(out->popup_labels[0], 24, "Feed");
                out->popup_enabled[0] = FUN_020a8b1c(self) ? 1 : 0;
                sub_copy_clean(out->popup_labels[1], 24, (*(s32 *)(self + 0x14) == 1) ? "Unequip" : "Equip");
                out->popup_enabled[1] = 1;
            }
        }
        return (u32)(unsigned long)out;
    }

    /* ---- HUD[11]: TECHNIQUES ---- */
    if (hud_id == 11) {
        s32 *self = *(s32 **)(g_ov004_mem + (0x02197f08u - 0x0211e640u));
        s32 st;
        int cls = 0;
        void *tm = FUN_0208f068();
        s32 lang = (s32)FUN_02077d98(FUN_02077930());
        const u32 *atk_counts = (const u32 *)(g_ov004_mem + (0x0212df68u - 0x0211e640u));
        void **atk_ptrs       = (void **)(g_ov004_mem + (0x0212ea38u - 0x0211e640u));
        const u32 *sup_counts = (const u32 *)(g_ov004_mem + (0x0212df50u - 0x0211e640u));
        void **sup_ptrs       = (void **)(g_ov004_mem + (0x0212ea2cu - 0x0211e640u));
        const u8 *heal_tbl    = g_ov004_mem + (0x0212dfb4u - 0x0211e640u);

        if (!self) return (u32)(unsigned long)out;
        st = self[2];
        if (st < 1 || st > 4) return (u32)(unsigned long)out;

        if (sm && FUN_02087138(sm) != 0) {
            u8 *slot = (u8 *)FUN_020870c4(sm);
            if (slot) cls = (int)(s8)slot[0x22];
        }
        if (cls < 0 || cls > 2) cls = 0;

        out->active    = 1;
        out->sub_state = st;
        sub_copy_clean(out->title, 32, "Techniques");

        if (st == 1) {
            /* Category select: Attack, Healing, Support */
            static const char *const kCatNames[3] = { "Attack", "Healing", "Support" };
            const u8 *ctbls[3];
            int ccnts[3];
            ctbls[0] = (const u8 *)atk_ptrs[cls]; ccnts[0] = (int)atk_counts[cls];
            ctbls[1] = heal_tbl;                  ccnts[1] = 2;
            ctbls[2] = (const u8 *)sup_ptrs[cls]; ccnts[2] = (int)sup_counts[cls];

            sub_copy_clean(out->list_title, 32, "Techniques");
            out->item_count = 3;
            out->row_count  = 3;
            out->sel        = self[4];
            if (out->sel < 0) out->sel = 0;
            if (out->sel > 2) out->sel = 2;

            for (i = 0; i < 3; i++) {
                int learned = sub_count_learned_techs(pl, ctbls[i], ccnts[i]);
                PszSubmenuRow *r = &out->rows[i];
                int rp = 0;
                sub_copy_clean(r->name, 32, kCatNames[i]);
                rp = sub_app_int(r->right_tag, 16, rp, learned);
                rp = sub_app_str(r->right_tag, 16, rp, " / ");
                sub_app_int(r->right_tag, 16, rp, ccnts[i]);
                r->dim = 0;
                r->icon_bank = 255u;
            }

            out->detail_valid = 1;
            out->tech_mode    = 0;
            sub_copy_clean(out->detail_name, 36, kCatNames[out->sel]);
            sub_copy_clean(out->detail_subtitle, 36, "Tap vs. Hold Charge");
            if (tm) {
                const char *h0 = (const char *)FUN_0208efa8(tm, lang, 5, 0);
                const char *h1 = (const char *)FUN_0208efa8(tm, lang, 5, 1);
                sub_copy_clean(out->tech_desc_norm, 128, h0 ? h0 : "Normal Technique.");
                sub_copy_clean(out->tech_desc_chg,  128, h1 ? h1 : "Charged Technique.");
            }
        } else {
            /* Technique list for Attack (2), Healing (3), or Support (4) */
            const u8 *tbl = (const u8 *)0;
            int cnt = 0;
            if (st == 2) {
                sub_copy_clean(out->list_title, 32, "Attack");
                tbl = (const u8 *)atk_ptrs[cls];
                cnt = (int)atk_counts[cls];
            } else if (st == 3) {
                sub_copy_clean(out->list_title, 32, "Healing");
                tbl = heal_tbl;
                cnt = 2;
            } else {
                sub_copy_clean(out->list_title, 32, "Support");
                tbl = (const u8 *)sup_ptrs[cls];
                cnt = (int)sup_counts[cls];
            }
            if (cnt < 0) cnt = 0;
            if (cnt > PSZ_SUB_MAX_ROWS) cnt = PSZ_SUB_MAX_ROWS;

            out->item_count = cnt;
            out->row_count  = cnt;
            out->sel        = self[5];
            if (out->sel < 0) out->sel = 0;
            if (cnt > 0 && out->sel >= cnt) out->sel = cnt - 1;

            for (i = 0; i < cnt && tbl; i++) {
                const u8 *ent = tbl + i * 20;
                u16 spr    = *(const u16 *)(ent + 0);
                u16 act_id = *(const u16 *)(ent + 12);
                s32 tidx   = *(const s32 *)(ent + 16);
                s32 lv     = pl ? FUN_020b7030((u8 *)pl + 0x20, tidx) : 0;
                PszSubmenuRow *r = &out->rows[i];
                sub_copy_clean(r->name, 32, sub_tech_spr_label(spr));
                if (lv > 0) {
                    int rp = sub_app_str(r->right_tag, 16, 0, "Lv ");
                    sub_app_int(r->right_tag, 16, rp, lv);
                    r->dim = 0;
                    r->icon_bank = (uint8_t)FUN_020afdf4((u32)act_id);
                    r->icon_spr  = (uint8_t)FUN_020afe00((u32)act_id);
                } else {
                    sub_copy_clean(r->right_tag, 16, "--");
                    r->dim = 1;
                    r->icon_bank = 255u;
                }
            }

            if (tbl && cnt > 0 && out->sel >= 0 && out->sel < cnt) {
                const u8 *ent = tbl + out->sel * 20;
                u16 spr     = *(const u16 *)(ent + 0);
                u32 desc_id = *(const u32 *)(ent + 4);
                u32 name_id = *(const u32 *)(ent + 8);
                u16 act_id  = *(const u16 *)(ent + 12);
                s32 tidx    = *(const s32 *)(ent + 16);
                s32 lv      = pl ? FUN_020b7030((u8 *)pl + 0x20, tidx) : 0;

                out->detail_valid = 1;
                sub_copy_clean(out->detail_name, 36, sub_tech_spr_label(spr));
                sub_copy_clean(out->detail_subtitle, 36, out->list_title);

                if (lv > 0) {
                    u8 *trow = (u8 *)FUN_02084778(tidx, lv);
                    out->tech_mode    = 1;
                    out->tech_level   = lv;
                    out->tech_pp_norm = trow ? (s32)trow[1] : 0;
                    out->tech_pp_chg  = trow ? (s32)trow[7] : 0;
                    sub_fill_icon_cell(&out->tech_icon_norm, (s32)act_id, 1);
                    sub_fill_icon_cell(&out->tech_icon_chg,  (s32)act_id + 1, 1);
                    if (tm) {
                        const char *n0 = (const char *)FUN_0208efa8(tm, lang, 5, (int)name_id);
                        const char *n1 = (const char *)FUN_0208efa8(tm, lang, 5, (int)name_id + 1);
                        const char *d0 = (const char *)FUN_0208efa8(tm, lang, 5, (int)desc_id);
                        const char *d1 = (const char *)FUN_0208efa8(tm, lang, 5, (int)desc_id + 1);
                        sub_copy_clean(out->tech_name_norm, 32,  n0 ? n0 : "");
                        sub_copy_clean(out->tech_name_chg,  32,  n1 ? n1 : "");
                        sub_copy_clean(out->tech_desc_norm, 128, d0 ? d0 : "");
                        sub_copy_clean(out->tech_desc_chg,  128, d1 ? d1 : "");
                    }
                } else {
                    const char *ul = tm ? (const char *)FUN_0208efa8(tm, lang, 5, 24) : (const char *)0;
                    out->tech_mode = 2;
                    sub_copy_clean(out->tech_desc_norm, 128,
                                   (ul && ul[0]) ? ul : "You have not learned this technique.");
                    sub_copy_clean(out->tech_desc_chg,  128,
                                   (ul && ul[0]) ? ul : "You have not learned this technique.");
                }
            }
        }
        return (u32)(unsigned long)out;
    }

    /* ---- HUD[12]: SAVE ---- */
    if (hud_id == 12) {
        u32 *self = *(u32 **)(g_ov004_mem + (0x02197f14u - 0x0211e640u));
        if (!self) return (u32)(unsigned long)out;
        s32 st = (s32)self[4];
        out->active = 1;
        out->sub_state = st;
        sub_copy_clean(out->title, 32, "Save");
        sub_copy_clean(out->list_title, 32, "Save Game");

        /* Populate character metadata lines */
        if (sm && FUN_02087138(sm) != 0) {
            u8 *p = (u8 *)FUN_020870c4(sm);
            if (p) {
                const char *cname = "Hunter";
                int pos = 0;
                if (g_psz_frontend_ui.active_slot >= 0 && g_psz_frontend_ui.active_slot < 3 &&
                    g_psz_frontend_ui.slots[g_psz_frontend_ui.active_slot].name[0]) {
                    cname = g_psz_frontend_ui.slots[g_psz_frontend_ui.active_slot].name;
                }
                s32 cid = (s32)p[80];
                s32 lv  = (s32)p[86];
                if (lv <= 0) lv = (s32)self[7];
                if (lv <= 0) lv = 1;
                pos = sub_app_str(out->save_meta_1, 64, pos, cname);
                pos = sub_app_str(out->save_meta_1, 64, pos, "   |   ");
                pos = sub_app_str(out->save_meta_1, 64, pos, psz_class_name_safe(cid));
                pos = sub_app_str(out->save_meta_1, 64, pos, "   |   Lv ");
                sub_app_int(out->save_meta_1, 64, pos, lv);
            }
        }
        {
            u32 raw_dt = self[9];
            s32 yr  = (s32)(raw_dt & 0x7fu) + 2000;
            s32 mon = (s32)((raw_dt >> 7) & 0x0fu);
            s32 day = (s32)((raw_dt >> 11) & 0x1fu);
            s32 hr  = (s32)((raw_dt >> 16) & 0xffu);
            s32 mn  = (s32)((raw_dt >> 24) & 0xffu);
            if (mon >= 1 && mon <= 12 && day >= 1 && day <= 31) {
                int p = sub_app_str(out->save_meta_2, 64, 0, "Last Save:  ");
                p = sub_app_2d(out->save_meta_2, 64, p, mon);
                p = sub_app_str(out->save_meta_2, 64, p, "/");
                p = sub_app_2d(out->save_meta_2, 64, p, day);
                p = sub_app_str(out->save_meta_2, 64, p, "/");
                p = sub_app_int(out->save_meta_2, 64, p, yr);
                p = sub_app_str(out->save_meta_2, 64, p, "  ");
                p = sub_app_2d(out->save_meta_2, 64, p, hr);
                p = sub_app_str(out->save_meta_2, 64, p, ":");
                sub_app_2d(out->save_meta_2, 64, p, mn);
            } else {
                sub_copy_clean(out->save_meta_2, 64, "Last Save:  --/--/----  --:--");
            }
        }
        {
            u32 secs = self[8];
            s32 mins = (s32)(secs / 60u);
            s32 hrs  = mins / 60;
            s32 rem  = mins % 60;
            int p = sub_app_str(out->save_meta_3, 64, 0, "Play Time:  ");
            p = sub_app_int(out->save_meta_3, 64, p, hrs);
            p = sub_app_str(out->save_meta_3, 64, p, ":");
            sub_app_2d(out->save_meta_3, 64, p, rem);
        }

        if (st <= 1) {
            out->popup_mode = 3;
            out->popup_count = 2;
            out->popup_cursor = (self[3] == 0u) ? 0 : 1;
            sub_copy_clean(out->popup_labels[0], 24, "Yes");
            sub_copy_clean(out->popup_labels[1], 24, "No");
            out->popup_enabled[0] = 1;
            out->popup_enabled[1] = 1;
            sub_copy_clean(out->popup_msg, 160, "Would you like to save? Ongoing quest data will not be saved.");
        } else if (st <= 4) {
            out->popup_mode = 4;
            sub_copy_clean(out->popup_msg, 160, "Saving data... Please do not turn off the power.");
        } else if (st == 5) {
            out->popup_mode = 4;
            sub_copy_clean(out->popup_msg, 160, "Your game has been saved.");
        } else {
            out->popup_mode = 4;
            sub_copy_clean(out->popup_msg, 160, "Unable to save game data.");
        }
        return (u32)(unsigned long)out;
    }

    return (u32)(unsigned long)out;
}

__attribute__((export_name("psz_port_query_shop_ui")))
u32 psz_port_query_shop_ui(void) {
    u8 *gsm = (u8 *)FUN_0200d16c();
    s32 gs = gsm ? *(s32 *)(gsm + 12) : -1;
    if (gs == 1 && (psz_inline_shop_cam_active() || psz_inline_npc_active())) {
        psz_inline_shop_query_ui(&g_psz_shop_ui);
    } else if (gs == 8) {
        psz_ov12_query_shop_ui(&g_psz_shop_ui);
    } else {
        g_psz_shop_ui.active = 0;
        g_psz_shop_ui.view_mode = 0;
    }
    return (u32)(unsigned long)&g_psz_shop_ui;
}

void psz_toggle_field_map_overlay(void) {
    g_psz_field_map_overlay = g_psz_field_map_overlay ? 0 : 1;
    FUN_020c193c(0, g_psz_field_map_overlay ? 4 : 1, 0, 0, -1);
}

__attribute__((export_name("psz_port_query_field_map")))
u32 psz_port_query_field_map(void) {
    PszFieldMapState *fm = &g_psz_field_map;
    u8 *gsm = (u8 *)FUN_0200d16c();
    s32 gs = gsm ? *(s32 *)(gsm + 12) : -1;
    s32 *hm = (gs == 1) ? (s32 *)FUN_02072af0() : (s32 *)0;
    s32 hud_id = hm ? hm[2] : -1;
    int i, j, p;

    if (gs != 1) {
        g_psz_field_map_overlay = 0;
    }

    fm->visible = (gs == 1 && hud_id <= 0 && g_psz_field_map_overlay != 0 && !psz_inline_shop_cam_active() && !psz_inline_npc_active()) ? 1 : 0;
    fm->is_grid = 0;
    fm->room_count = 0;
    fm->cur_col = -1;
    fm->cur_row = -1;
    fm->min_col = 0;
    fm->max_col = 0;
    fm->min_row = 0;
    fm->max_row = 0;
    fm->player_yaw = 0;

    if (!fm->visible) {
        return (u32)(unsigned long)fm;
    }

    {
        u8 *mgr = FUN_020b77e4();
        u8 *stage = (u8 *)DAT_02108c64;
        s32 party_room[4] = { -1, -1, -1, -1 };
        u8 active_party_mask = 0u;

        if (DAT_02108d04 && stage) {
            u16 yaw = *(u16 *)((u8 *)DAT_02108d04 + 0xc0);
            s32 rrot = FUN_02032854(stage);
            fm->player_yaw = (s32)((yaw + (u32)rrot) & 0xffffu);
        }
        if (FUN_02085438()) {
            for (p = 0; p < 4; p++) {
                u8 *actor = FUN_0208555c(p);
                if (!actor) continue;
                s32 pid = *(s32 *)(actor + 252);
                if (pid < 0 || pid >= 4) continue;
                u8 *pst = FUN_020856f4(pid);
                if (!pst) continue;
                party_room[pid] = (s32)(s8)pst[2];
                active_party_mask |= (u8)(1u << pid);
            }
        }
        if (active_party_mask == 0u) active_party_mask = 1u;

        if (mgr && stage && *(s32 *)(mgr + 8) == 0) {
            s32 count = (s32)(s8)mgr[0];
            s32 cur_room_id = (s32)(s8)stage[22];
            int out_n = 0;
            fm->is_grid = 1;
            fm->min_col = 127;
            fm->max_col = -128;
            fm->min_row = 127;
            fm->max_row = -128;

            for (i = 0; i < count && out_n < PSZ_MAP_MAX_ROOMS; i++) {
                u8 *rec = FUN_020b7798(mgr, i);
                if (!rec) continue;
                s32 rid = *(s32 *)rec;
                u8 *room = FUN_02032ca0(stage, rid);
                if (!room) continue;

                PszMapRoom *mr = &fm->rooms[out_n];
                s8 col = (s8)room[46];
                s8 row = (s8)room[47];
                u8 flags = 0u;
                u8 doors = 0u;
                u8 adir = 0u;
                u8 pmask = 0u;
                s32 rstate = FUN_02032f00(stage, rid);

                if (rid == cur_room_id) {
                    flags |= PSZ_MAP_FLAG_CURRENT;
                    fm->cur_col = (s32)col;
                    fm->cur_row = (s32)row;
                }
                if (rec[17] & 1u) flags |= PSZ_MAP_FLAG_WARP_NEXT;
                if (rec[17] & 2u) flags |= PSZ_MAP_FLAG_WARP_BACK;
                if (rec[17] & 8u) flags |= PSZ_MAP_FLAG_ARROW_BOSS;
                if (rec[17] & 4u) flags |= PSZ_MAP_FLAG_ARROW_EXIT;
                if (rstate == 1)  flags |= PSZ_MAP_FLAG_STATE_HEAL;
                else if (rstate >= 2) flags |= PSZ_MAP_FLAG_STATE_EVENT;

                if (rec[17] & 12u) {
                    u16 ang = *(u16 *)(rec + 18);
                    if (ang == 0u) adir = 0u;
                    else if (ang == 0xc000u) adir = 1u;
                    else if (ang == 0x8000u) adir = 2u;
                    else adir = 3u;
                }

                {
                    s32 dn = (s32)(s8)rec[16];
                    for (j = 0; j < dn && j < 4; j++) {
                        s8 kind = (s8)rec[12 + j];
                        if (kind == -1) continue;
                        u16 ang = *(u16 *)(rec + 4 + j * 2);
                        u32 dir = 0u;
                        if (ang == 0u) dir = 0u;
                        else if (ang == 0x4000u) dir = 1u;
                        else if (ang == 0x8000u) dir = 2u;
                        else dir = 3u;
                        s32 ds = FUN_02032f3c(stage, rid, (s32)dir);
                        u8 code = (ds == 0) ? PSZ_MAP_DOOR_OPEN
                                : (ds == 1 ? PSZ_MAP_DOOR_LOCKED : PSZ_MAP_DOOR_KEY);
                        doors = (u8)((doors & ~(3u << (dir * 2u))) | ((u32)code << (dir * 2u)));
                    }
                }

                for (p = 0; p < 4; p++) {
                    if (party_room[p] == rid) pmask |= (u8)(1u << p);
                }

                mr->col = col;
                mr->row = row;
                mr->flags = flags;
                mr->doors = doors;
                mr->arrow_dir = adir;
                mr->party_mask = pmask;
                mr->pad[0] = 0u;
                mr->pad[1] = 0u;

                if ((s32)col < fm->min_col) fm->min_col = (s32)col;
                if ((s32)col > fm->max_col) fm->max_col = (s32)col;
                if ((s32)row < fm->min_row) fm->min_row = (s32)row;
                if ((s32)row > fm->max_row) fm->max_row = (s32)row;
                out_n++;
            }
            fm->room_count = out_n;
            if (out_n == 0) {
                fm->min_col = fm->max_col = fm->min_row = fm->max_row = 0;
            }
        } else {
            /* Single-room zone (Dairon City, Boss Arena, etc.) */
            fm->is_grid = 0;
            fm->room_count = 1;
            fm->cur_col = 0;
            fm->cur_row = 0;
            fm->min_col = 0;
            fm->max_col = 0;
            fm->min_row = 0;
            fm->max_row = 0;
            fm->rooms[0].col = 0;
            fm->rooms[0].row = 0;
            fm->rooms[0].flags = PSZ_MAP_FLAG_CURRENT;
            fm->rooms[0].doors = 0u;
            fm->rooms[0].arrow_dir = 0u;
            fm->rooms[0].party_mask = active_party_mask;
            fm->rooms[0].pad[0] = 0u;
            fm->rooms[0].pad[1] = 0u;
        }
    }
    return (u32)(unsigned long)fm;
}

/* Exact PSZ 16-byte name record decoder (matches src/arm9/FUN_020c4500.c & FUN_020c3788.c):
 *   rec16[0] == 1 -> single-byte ASCII at rec16 + 2 (up to 14 chars, USA default)
 *   rec16[0] == 0/2 -> UTF-16LE at rec16 + 2 (up to 7 chars, fullwidth/JP/symbols)
 * Stops on both 0x00 and PSZ string terminator 0x01, and strips control bytes (e.g. trailing
 * \r\n from NPC name message tables loaded by FUN_02099920 so "Sarisa\r\n" never becomes "Sarisa??"). */
static void fe_decode_psz_name(char *dst, int cap, const u8 *rec16) {
    int out = 0;
    int i;
    if (!dst || cap <= 0) return;
    dst[0] = '\0';
    if (!rec16) return;
    if (rec16[0] == 1u) {
        for (i = 0; i < 14 && out + 1 < cap; i++) {
            u8 c = rec16[2 + i];
            if (c == 0u || c == 1u) break;
            if (c < 0x20u) continue;
            dst[out++] = (c <= 0x7eu) ? (char)c : '?';
        }
    } else {
        for (i = 0; i < 7 && out + 1 < cap; i++) {
            u16 ch = (u16)(rec16[2 + i * 2] | ((u16)rec16[2 + i * 2 + 1] << 8));
            if (ch == 0u || ch == 1u) break;
            if (ch < 0x20u) continue;
            if (ch <= 0x7eu) {
                dst[out++] = (char)ch;
            } else if (ch >= 0xff01u && ch <= 0xff5eu) {
                /* Fullwidth ASCII -> printable ASCII */
                dst[out++] = (char)(ch - 0xff01u + 0x21u);
            } else if (ch == 0x3000u) {
                dst[out++] = ' ';
            } else {
                dst[out++] = '?';
            }
        }
    }
    while (out > 0 && dst[out - 1] == ' ') out--;
    dst[out] = '\0';
}

extern u32 DAT_0211a3c0;
extern u8  DAT_overlay_13__0211fac0[];
extern s32 FUN_overlay_13__0211f064(u8 *);
extern s32 FUN_0207315c(void);
extern s32 FUN_02073310(void);
extern s32 FUN_020bb0bc(void);
extern void *FUN_020bb0c8(s32);
extern s32 FUN_020b3bc8(void *);
extern void *FUN_020b3cbc(void *, s32);

static void fe_decode_utf16_name(char *dst, int cap, const u8 *src, int max_chars) {
    int out = 0, i;
    if (!dst || cap <= 0) return;
    dst[0] = '\0';
    if (!src) return;
    for (i = 0; i < max_chars && out + 1 < cap; i++) {
        u16 ch = (u16)(src[i * 2] | ((u16)src[i * 2 + 1] << 8));
        if (ch == 0u) break;
        if (ch >= 0x20u && ch <= 0x7eu) dst[out++] = (char)ch;
        else if (ch >= 0xff01u && ch <= 0xff5eu) dst[out++] = (char)(ch - 0xff01u + 0x21u);
        else if (ch == 0x3000u) dst[out++] = ' ';
        else dst[out++] = '?';
    }
    dst[out] = '\0';
}
extern s32 psz_ov4_target_info_active(void);
extern void psz_ov4_query_target_info(s32 *out_mode, s32 *out_attr, s32 *out_extra,
                                      char *out_name, int name_cap,
                                      char *out_desc, int desc_cap);
extern void *FUN_02077794(void *);
extern void  FUN_02077b40(void *, void *);
extern int   FUN_020b0494(void *);

__attribute__((export_name("psz_port_query_frontend_ui")))
u32 psz_port_query_frontend_ui(void) {
    PszFrontendUiState *st = &g_psz_frontend_ui;
    u8 *gsm = (u8 *)FUN_0200d16c();
    u8 *sm = (u8 *)FUN_02086e3c();
    s32 gs = gsm ? *(s32 *)(gsm + 12) : -1;

    st->gs = gs;
    st->page_id = -1;
    st->cursor = 0;
    st->sub_cursor = 0;
    st->item_count = 0;
    st->active_slot = -1;
    st->dressing_room = ((s8)DAT_0211a208[1] == 1) ? 1 : 0;
    st->can_input = 0;
    st->hud_id = -1;
    st->play_lv = 0;
    st->play_hp = 0;
    st->play_max_hp = 0;
    st->play_pp = 0;
    st->play_max_pp = 0;
    st->play_pb = 0;
    st->play_meseta = 0;
    st->play_exp = 0;
    st->play_next_exp = 0;
    st->play_atp = 0;
    st->play_dfp = 0;
    st->play_mst = 0;
    st->play_evp = 0;
    st->play_ata = 0;
    st->pal_page = 0;
    {
        int pi;
        for (pi = 0; pi < 6; pi++) st->pal_slots[pi] = -1;
        for (pi = 0; pi < 3; pi++) st->pal_states[pi] = 0;
    }
    st->sm_state = -1;
    st->sm_cursor = 0;
    st->sm_sub_cursor = 0;
    st->sm_count = 0;
    {
        int si;
        for (si = 0; si < 9; si++) { st->sm_ids[si] = -1; st->sm_enabled[si] = 0; }
    }
    st->target_active = 0;
    st->target_mode = 0;
    st->target_attr = -1;
    st->target_extra = 0;
    st->target_name[0] = '\0';
    st->target_desc[0] = '\0';
    {
        int pi;
        for (pi = 0; pi < 3; pi++) {
            st->party_lv[pi]      = 0;
            st->party_slot[pi]    = -1;
            st->pal_live_id[pi]   = -1;
            st->pal_live_bank[pi] = -1;
            st->pal_live_spr[pi]  = 0;
            st->pal_live_qty[pi]  = -1;
        }
    }
    st->party_count = 0;
    {
        int pi;
        for (pi = 0; pi < 3; pi++) {
            st->party[pi].hp = 0;
            st->party[pi].max_hp = 0;
            st->party[pi].flags = 0;
            st->party[pi].status = 0;
            st->party[pi].name[0] = '\0';
        }
    }
    {
        extern s32 psz_port_get_save_page(void);
        st->save_page = psz_port_get_save_page();
    }
    st->frame_tick++;

    if (sm && FUN_02087138(sm) != 0) {
        s32 aslot = *(s32 *)(sm + 0x38);
        if (aslot >= 0 && aslot < 3) st->active_slot = aslot;
    }

    st->msg_text[0] = '\0';
    st->story_name[0] = '\0';
    st->story_visible = 0;
    if ((gs == 12 || gs == 1) && st->active_slot >= 0) {
        const u8 *src = (const u8 *)FUN_020870c4(sm);
        if (src) {
            st->slots[st->active_slot].class_id = (s32)src[36];
            st->cc_head = src[37];
            st->cc_hair_col = src[38];
            st->cc_skin = src[39];
            st->cc_costume = src[40];
            /* After creation, the color lives on the equipped Mag. */
            const u8 *mag = (const u8 *)FUN_020b08a0(sm);
            st->cc_mag_col = mag && mag[0]==0 && mag[1]==17 ? mag[2] : -1;
        }
    }
    if (gs == 12) {
        extern void psz_ov017_query_dialog(PszFrontendUiState *);
        psz_ov017_query_dialog(st);
    } else if (gs == 1) {
        s32 *hm = (s32 *)FUN_02072af0();
        void *hud_src = FUN_02077930();
        extern int  psz_inline_npc_active(void);
        extern void psz_inline_npc_query(PszFrontendUiState *);
        if (psz_inline_shop_cam_active()) {
            st->hud_id = 19; /* hide gameplay HUD cleanly during live-3D inline shop & camera glide */
        } else if (psz_inline_npc_active()) {
            st->hud_id = 20; /* live in-engine 3D town NPC speech balloon */
            psz_inline_npc_query(st);
        } else if (hm) {
            st->hud_id = hm[2];
        }
        if (st->hud_id == 15 || st->hud_id == 16) {
            extern char g_psz_hud_msg_text[256];
            int mi = 0;
            while (mi < 255 && g_psz_hud_msg_text[mi]) {
                st->msg_text[mi] = g_psz_hud_msg_text[mi];
                mi++;
            }
            st->msg_text[mi] = '\0';
        } else if (st->hud_id == 7) {
            extern void psz_ov4_query_death_ui(s32 *, s32 *, char *, int, char *, int);
            psz_ov4_query_death_ui(&st->page_id, &st->cursor,
                                   st->msg_text, (int)sizeof(st->msg_text),
                                   st->story_choices, (int)sizeof(st->story_choices));
        }
        if (st->hud_id <= 0) {
            psz_ov4_query_target_info(&st->target_mode, &st->target_attr, &st->target_extra,
                                      st->target_name, (int)sizeof(st->target_name),
                                      st->target_desc, (int)sizeof(st->target_desc));
            st->target_active = (st->target_mode > 0) ? 1 : 0;
        }
        if (hud_src) {
            u8 prec[0x88];
            s32 pcnt;
            int pi;
            FUN_02077794(prec);
            FUN_02077b40(hud_src, prec);
            pcnt = *(s32 *)(prec + 0x84);
            if (pcnt < 0) pcnt = 0;
            if (pcnt > 3) pcnt = 3;
            st->party_count = pcnt;
            for (pi = 0; pi < pcnt; pi++) {
                const u8 *r = prec + pi * 0x2c;
                s32 pslot = *(const s32 *)(r + 0x0c);
                u8 *pactor = (pslot >= 0 && pslot < 4) ? FUN_0208555c(pslot) : (u8 *)0;
                st->party[pi].max_hp = *(const s32 *)(r + 0x00);
                st->party[pi].hp     = *(const s32 *)(r + 0x04);
                st->party[pi].flags  = (s32)((*(const u32 *)(r + 0x08) >> 5) & 3u);
                st->party[pi].status = (*(const s32 *)(r + 0x10) > 0) ? *(const s32 *)(r + 0x14) : 0;
                fe_decode_psz_name(st->party[pi].name, (int)sizeof(st->party[pi].name), r + 0x1c);
                st->party_slot[pi]   = pslot;
                st->party_lv[pi]     = pactor ? (s32)pactor[0x7a] : 0;
            }
        }
        if (DAT_02108d04 && hud_src) {
            u32 stats_buf[10];
            const u8 *sb = (const u8 *)stats_buf;
            u8 *pl = (u8 *)DAT_02108d04;
            u8 eq_a[16], eq_b[16];
            FUN_02077b30(hud_src, stats_buf);
            st->play_lv     = (s32)sb[0];
            st->play_pb     = (s32)sb[1];
            st->play_max_hp = *(const s32 *)(sb + 4);
            st->play_hp     = *(const s32 *)(sb + 8);
            st->play_max_pp = *(const s32 *)(sb + 12);
            st->play_pp     = *(const s32 *)(sb + 16);
            if (sm) {
                FUN_02039534(eq_a, FUN_020b07b0(sm));
                FUN_02039534(eq_b, FUN_020b0828(sm));
                st->play_atp = FUN_020b5b64(pl + 0x20, eq_a, -1);
                st->play_dfp = FUN_020b5e54(pl + 0x20, eq_b, -1);
                st->play_mst = FUN_020b5c64(pl + 0x20, eq_a, -1);
                st->play_evp = FUN_020b5f5c(pl + 0x20, eq_b, -1);
                st->play_ata = FUN_020b5d54(pl + 0x20, eq_a, -1);
            }
            /* Live 6-slot Action Palette (Page 1 & Page 2) + Active Page Live Icons (context/charged/qty) */
            {
                u8 *ap = (u8 *)FUN_overlay_4__0211fa60();
                s32 cur_set = (ap && *(s32 *)ap == 1) ? 1 : 0;
                int s, k;
                st->pal_page = cur_set;
                for (s = 0; s < 2; s++) {
                    for (k = 0; k < 3; k++) {
                        u8 *ent = (u8 *)FUN_02077c44(hud_src, s, k);
                        if (ent) {
                            st->pal_slots[s * 3 + k] = *(s32 *)(ent + 4);
                            if (s == cur_set) st->pal_states[k] = *(s32 *)(ent + 0);
                        }
                    }
                }
                for (k = 0; k < 3; k++) {
                    u8 *ent = (u8 *)FUN_02077c18(hud_src, k);
                    if (ent) {
                        s32 act_id = *(s32 *)(ent + 4);
                        st->pal_live_id[k] = act_id;
                        if (act_id >= 0 && act_id != 0x2a && act_id != 0x2b) {
                            u32 bank = FUN_020afdf4((u32)act_id);
                            u32 spr  = FUN_020afe00((u32)act_id);
                            if (bank <= 1u && spr < 32u) {
                                st->pal_live_bank[k] = (s32)bank;
                                st->pal_live_spr[k]  = (s32)spr;
                            }
                            if (act_id >= 0x1b && act_id <= 0x29) {
                                st->pal_live_qty[k] = (s32)FUN_overlay_4__02120084((void *)0, act_id);
                            }
                        }
                    }
                }
            }
        }
        /* Live HUD[1] Start Menu state & visible entries */
        if (st->hud_id == 1) {
            u8 *sm_obj = (u8 *)FUN_overlay_4__0212066c();
            if (sm_obj) {
                s32 cnt = *(s32 *)(sm_obj + 0x158);
                int i;
                if (cnt < 0) cnt = 0;
                if (cnt > 9) cnt = 9;
                st->sm_state      = *(s32 *)(sm_obj + 0x88);
                st->sm_cursor     = *(s32 *)(sm_obj + 0x90);
                st->sm_sub_cursor = *(s32 *)(sm_obj + 0x94);
                st->sm_count      = cnt;
                for (i = 0; i < cnt; i++) {
                    u8 *ent = sm_obj + 0xa4 + i * 20;
                    u32 id = *(u32 *)ent;
                    int en = 1;
                    if (id == 5u) en = FUN_overlay_4__02121884(sm_obj);
                    else if (id == 11u) en = FUN_overlay_4__02121abc(sm_obj);
                    else if (id == 7u && *(u16 *)(ent + 12) == 0x2au) en = 0;
                    st->sm_ids[i] = (s32)id;
                    st->sm_enabled[i] = en;
                }
            }
        }
        if (sm && st->active_slot >= 0 && st->active_slot < 3) {
            const u8 *src = (const u8 *)FUN_020870c4(sm);
            if (src) {
                PszFrontendSlot *sl = &st->slots[st->active_slot];
                s32 exp_cur = *(const s32 *)(src + 0x2c);
                s32 exp_req = *(const s32 *)(src + 0x30);
                sl->occupied = (src[100] != 0) ? 1 : 0;
                sl->level = (st->play_lv > 0) ? st->play_lv : (s32)src[86];
                sl->class_id = (s32)src[36];
                sl->meseta = *(const s32 *)(src + 52);
                sl->playtime_sec = *(const s32 *)(src + 104);
                st->play_meseta = sl->meseta;
                st->play_exp = exp_cur;
                st->play_next_exp = (exp_req > exp_cur) ? (exp_req - exp_cur) : 0;
                fe_decode_psz_name(sl->name, (int)sizeof(sl->name), src);
            }
        }
    } else if (gs == 8) {
        st->page_id = (s32)DAT_0211a3c0; /* 0 = Guild Quest Counter, 1..9 = Trunk/Shops/Collectors */
        if (sm && FUN_02087138(sm) != 0) {
            st->item_count = (s32)FUN_020b0494((u8 *)sm + 0x10); /* live bag items used */
            st->sub_cursor = (s32)*(s16 *)((u8 *)sm + 0x18);     /* live bag capacity (40) */
            if (st->active_slot >= 0 && st->active_slot < 3) {
                const u8 *src = (const u8 *)FUN_020870c4(sm);
                if (src) {
                    PszFrontendSlot *sl = &st->slots[st->active_slot];
                    sl->occupied = (src[100] != 0) ? 1 : 0;
                    sl->level = (s32)src[86];
                    sl->class_id = (s32)src[36];
                    sl->meseta = *(const s32 *)(src + 52);
                    sl->playtime_sec = *(const s32 *)(src + 104);
                    st->play_lv = sl->level;
                    st->play_meseta = sl->meseta;
                    fe_decode_psz_name(sl->name, (int)sizeof(sl->name), src);
                }
            }
        }
    } else if (gs == 10) {
        st->page_id = 0;
        st->cursor = g_ov10_opt_cursor;
        st->item_count = 6;
        st->can_input = g_ov10_exiting ? 0 : 1;
    } else if (gs == 3) {
        u8 *g = DAT_overlay_14__0212218c;
        s32 pid = *(s32 *)(g + 12);
        u32 *pg = *(u32 **)(g + 16);
        st->page_id = pid;
        st->can_input = ov14_can_accept_input(DAT_overlay_14__02122198);
        if (pg) {
            st->cursor = (s32)pg[1];
            if (pid == 0) {
                int i;
                extern void psz_refresh_all_15_slots(void);
                st->item_count = 5;
                if (g_all_slots_dirty) psz_refresh_all_15_slots();
                for (i = 0; i < 3; i++) {
                    const u8 *row_data = ((const u8 *)pg) + 16 + i * 72 + 4;
                    PszFrontendSlot *sl = &st->slots[i];
                    sl->occupied = (row_data[3] != 0) ? 1 : 0;
                    if (sl->occupied) {
                        sl->level = (s32)row_data[4];
                        sl->class_id = (s32)row_data[44];
                        sl->playtime_sec = *(const s32 *)(row_data + 52);
                        fe_decode_psz_name(sl->name, (int)sizeof(sl->name), row_data + 8);
                    } else {
                        sl->level = 0;
                        sl->class_id = 0;
                        sl->playtime_sec = 0;
                        sl->meseta = 0;
                        sl->name[0] = '\0';
                    }
                    if (st->save_page >= 0 && st->save_page < 5) {
                        g_all_slots_cache[st->save_page * 3 + i] = *sl;
                    }
                }
                for (i = 0; i < 15; i++) st->all_slots[i] = g_all_slots_cache[i];
                st->all_slots_valid = 1;
            } else if (pid == 2) {
                st->item_count = 5;
                if (sm && st->active_slot >= 0 && st->active_slot < 3) {
                    const u8 *src = (const u8 *)FUN_020870c4(sm);
                    if (src) {
                        PszFrontendSlot *sl = &st->slots[st->active_slot];
                        sl->occupied = (src[100] != 0) ? 1 : 0;
                        sl->level = (s32)src[86];
                        sl->class_id = (s32)src[36];
                        sl->meseta = *(const s32 *)(src + 52);
                        sl->playtime_sec = *(const s32 *)(src + 104);
                        fe_decode_psz_name(sl->name, (int)sizeof(sl->name), src);
                    }
                }
            } else if (pid == 1) {
                st->item_count = 2;
                st->sub_cursor = (s32)pg[4];
            }
        }
    } else if (gs == 9) {
        u8 *g = DAT_overlay_11__02124b10;
        u8 *app = DAT_overlay_11__02156b38;
        s32 pid = *(s32 *)(g + 12);
        u32 *pg = *(u32 **)(g + 16);
        st->page_id = pid;
        st->can_input = FUN_overlay_11__02122560(DAT_overlay_11__02124b1c);
        if (pg) {
            if (pid == 0) {
                st->cursor = (s32)pg[1];
                st->item_count = (s32)pg[2];
                st->sub_cursor = (s32)pg[9]; /* 0=Race, 1=Human, 2=CAST, 3=Newman */
            } else if (pid == 1) {
                s32 cur = (s32)pg[18]; /* 0..6 (Dressing Room skips row 5 -> pg[18]==6) */
                if (st->dressing_room && cur >= 6) cur = 5;
                st->cursor = cur;
                st->item_count = st->dressing_room ? 6 : 7;
            } else {
                st->cursor = (s32)pg[1];
                st->item_count = 2;
            }
        }
        st->cc_class_id = (s32)app[36];
        st->cc_head     = (s32)app[37];
        st->cc_hair_col = (s32)app[38];
        st->cc_skin     = (s32)app[39];
        st->cc_costume  = (s32)app[40];
        st->cc_mag_col  = (s32)app[44];
        {
            int vidx = 0;
            u8 tag = app[41];
            if (tag != 254u) {
                int vi;
                vidx = 8; /* unmatched (0xff) = Voice None (#79) */
                for (vi = 0; vi < 8; vi++) {
                    if (tag == (u8)FUN_overlay_11__02123008(app, vi)) {
                        vidx = vi;
                        break;
                    }
                }
            }
            st->cc_voice = vidx;
        }
        fe_decode_psz_name(st->cc_name, (int)sizeof(st->cc_name), app);
    } else if (gs == 4 || gs == 5 || gs == 6) {
        u8 *ov13 = DAT_overlay_13__0211fac0;
        s32 lstate = (gs == 4) ? *(s32 *)(ov13 + 12) : 0;
        s32 lmode  = (gs == 4) ? *(s32 *)(ov13 + 16) : 0;
        s32 rsel   = (gs == 4) ? *(s32 *)(ov13 + 20) : 0;
        s32 peers  = FUN_0207315c();
        s32 rstat  = FUN_02073310();
        st->page_id    = lstate;
        st->cursor     = (lstate == 2) ? rsel : lmode;
        st->sub_cursor = peers;
        st->play_lv    = lmode;
        st->play_pb    = rstat;
        st->can_input  = (gs == 4) ? FUN_overlay_13__0211f064(ov13 + 44) : 1;
        if (lstate == 0) {
            st->item_count = 2;
        } else if (lstate == 2) {
            s32 rcnt = FUN_020bb0bc();
            int i;
            if (rcnt < 0) rcnt = 0;
            if (rcnt > 4) rcnt = 4;
            st->item_count = rcnt;
            st->party_count = (rcnt > 3) ? 3 : rcnt;
            for (i = 0; i < rcnt; i++) {
                u8 *bss = (u8 *)FUN_020bb0c8(i);
                char rname[16];
                rname[0] = '\0';
                if (bss && !FUN_020b3bc8(bss + 80)) {
                    const u8 *u16p = (const u8 *)FUN_020b3cbc(bss + 80, 0);
                    fe_decode_utf16_name(rname, (int)sizeof(rname), u16p, 10);
                }
                if (!rname[0]) {
                    rname[0] = 'P'; rname[1] = 'a'; rname[2] = 'r'; rname[3] = 't'; rname[4] = 'y';
                    rname[5] = ' '; rname[6] = (char)('1' + i); rname[7] = '\0';
                }
                if (i < 3) {
                    int k;
                    for (k = 0; k < 15 && rname[k]; k++) st->party[i].name[k] = rname[k];
                    st->party[i].name[k] = '\0';
                    st->party[i].hp = 1;
                } else {
                    int k;
                    for (k = 0; k < 15 && rname[k]; k++) st->target_name[k] = rname[k];
                    st->target_name[k] = '\0';
                }
            }
        } else {
            st->item_count = peers;
        }
        if (sm && st->active_slot >= 0 && st->active_slot < 3) {
            const u8 *src = (const u8 *)FUN_020870c4(sm);
            if (src) {
                PszFrontendSlot *sl = &st->slots[st->active_slot];
                sl->occupied = (src[100] != 0) ? 1 : 0;
                sl->level = (s32)src[86];
                sl->class_id = (s32)src[36];
                sl->meseta = *(const s32 *)(src + 52);
                sl->playtime_sec = *(const s32 *)(src + 104);
                fe_decode_psz_name(sl->name, (int)sizeof(sl->name), src);
            }
        }
    }

    return (u32)(unsigned long)st;
}

/* ============================================================================
 * Native Dual-Stick Controls: True 360-Degree Analog Movement + Smooth
 * Right-Stick Horizontal Camera Orbit (shared across PS Vita, Desktop, Web, Android)
 * ============================================================================ */
static s32 g_analog_lx = 0;   /* -127..+127 (left..right) */
static s32 g_analog_ly = 0;   /* -127..+127 (up..down) */
static s32 g_analog_rx = 0;   /* -127..+127 (left..right) */
static int g_cam_manual_cooldown = 0;
static int g_cam_auto_follow = 1;  /* 1 = classic auto-follow behind movement, 0 = manual/free camera */
static int g_cam_rstick_sens = 100;/* right-stick orbit sensitivity % (50..200, default 100) */
static int g_port_options_request = 0;
static u32 g_extra_btns = 0u;
static u32 g_extra_btns_prev = 0u;
static int g_dodge_pending = 0;    /* >0 countdown frames after L2/Shift rising edge */
static int g_interact_pending = 0; /* >0 countdown frames after PC 'E' interact rising edge */
static int g_confirm_south = 1;    /* 1 = Western Standard (South=Confirm+Interact), 0 = JP/Nintendo (East) */
static int g_live_menu_walk = 1;   /* 1 = PSO/PSU-style analog walk while navigating open menus with D-Pad (ON by default) */
static int g_ctx_slot = -1;        /* Action Palette slot currently holding contextual icon 0 (-1=none, 0=East, 1=South) */
static u32 g_dev_exp_mult = 1u;    /* Local-only dev/test EXP multiplier (1, 5, 20, 100); defaults to 1 (retail) */
static int g_dev_god_mode = 0;     /* Local-only dev/test infinite HP */
static int g_dev_inf_pp = 0;       /* Local-only dev/test infinite PP */
static int g_dev_raw_exp_bypass = 0;

/* ============================================================================
 * 15 Character Save Slots (5 Pages x 3 Slots, 100% Retail 64 KiB Compatible)
 * Page 0 (Slots 1-3) uses exact retail EEPROM blocks 4..9 inside 0x00000..0x0FFFF.
 * Pages 1-4 (Slots 4-15) use blocks 13..36 starting at exact offset 0x10000
 * (routed by hosts into sidecar psz_save_ext.sav while keeping psz_save.sav 64 KiB).
 * Shared Joint Trunk, Catalog, Play Record, Visual Chat & System stay unified!
 * ============================================================================ */
static s32 g_save_page = 0;         /* Active character bank page 0..4 */
static s32 g_pending_save_page = -1;

__attribute__((export_name("psz_port_get_save_page")))
s32 psz_port_get_save_page(void) {
    return g_save_page;
}

__attribute__((export_name("psz_port_set_save_page")))
void psz_port_set_save_page(s32 page) {
    if (page >= 0 && page < 5 && page != g_save_page) {
        g_pending_save_page = page;
    }
}

void psz_port_set_save_page_now(s32 page) {
    if (page >= 0 && page < 5) {
        g_save_page = page;
        g_pending_save_page = -1;
    }
}

/* Direct physical keyboard typing into ov011 Page 2 (Character Name Input).
 * code: 32..126 = append ASCII char, 8 = Backspace, 13 = Confirm/OK, 27 = Cancel. */
__attribute__((export_name("psz_port_inject_name_key")))
s32 psz_port_inject_name_key(s32 code) {
    extern void *FUN_overlay_11__0211ec64(void);
    u8 *gsm = (u8 *)FUN_0200d16c();
    if (!gsm || *(s32 *)(gsm + 0x0c) != 9) return 0;
    u8 *g = DAT_overlay_11__02124b10;
    if (!g || *(s32 *)(g + 12) != 2) return 0;
    char *kb = (char *)FUN_overlay_11__0211ec64();
    if (!kb || *(u32 *)(kb + 168) != 0u) return 0;
    int wide = (*(u32 *)kb <= 3u && ((1u << *(u32 *)kb) & 11u)) ? 1 : 0;
    if (wide) return 0;
    unsigned char *buf = *(unsigned char **)(kb + 140);
    int max_len = *(int *)(kb + 144);
    short len = *(short *)(kb + 162);
    if (!buf || max_len <= 0) return 0;
    if (code >= 32 && code <= 126) {
        if (len < max_len) {
            *(u16 *)(kb + 160) = (u16)code;
            *(u32 *)(kb + 164) = 1u;
            FUN_020c193c(0, 0, 0, 0, -1);
            return 1;
        }
    } else if (code == 8) {
        if (len > 0) {
            len--;
            buf[len] = 0;
            *(short *)(kb + 162) = len;
            *(u16 *)(kb + 160) = 0u;
            *(u32 *)(kb + 164) = 1u;
            FUN_020c193c(0, 1, 0, 0, -1);
            return 1;
        }
    } else if (code == 13) {
        if (len > 0) {
            *(u32 *)(kb + 164) = 2u;
            FUN_020c193c(0, 0, 0, 0, -1);
            return 1;
        }
    } else if (code == 27) {
        *(u32 *)(kb + 164) = 3u;
        FUN_020c193c(0, 1, 0, 0, -1);
        return 1;
    }
    return 0;
}

void psz_refresh_all_15_slots(void) {
    extern int FUN_020c4848(void);
    extern int FUN_020c49e8(int, void *);
    extern int FUN_020c4ec8(void);
    extern u32 *DAT_0211ceec;
    static u8 tmp_slot[3444];
    int bank, sl;
    if (!FUN_020c4848()) return;
    for (bank = 0; bank < 5; bank++) {
        for (sl = 0; sl < 3; sl++) {
            int idx = bank * 3 + sl;
            int blk_pri = (bank == 0) ? (4 + sl) : (13 + (bank - 1) * 6 + sl);
            int blk_bak = (bank == 0) ? (7 + sl) : (16 + (bank - 1) * 6 + sl);
            if (DAT_0211ceec) DAT_0211ceec[6] = 0u;
            int ok = FUN_020c49e8(blk_pri, tmp_slot);
            if (!ok && FUN_020c4ec8() == 102) {
                if (DAT_0211ceec) DAT_0211ceec[6] = 0u;
                ok = FUN_020c49e8(blk_bak, tmp_slot);
            }
            if (DAT_0211ceec) DAT_0211ceec[6] = 0u;
            PszFrontendSlot *out = &g_all_slots_cache[idx];
            if (ok && tmp_slot[100] != 0) {
                out->occupied = 1;
                out->level = (s32)tmp_slot[86];
                out->class_id = (s32)tmp_slot[36];
                out->meseta = *(const s32 *)(tmp_slot + 52);
                out->playtime_sec = *(const s32 *)(tmp_slot + 104);
                fe_decode_psz_name(out->name, (int)sizeof(out->name), tmp_slot);
            } else {
                out->occupied = 0;
                out->level = 0;
                out->class_id = 0;
                out->meseta = 0;
                out->playtime_sec = 0;
                out->name[0] = '\0';
            }
        }
    }
    g_all_slots_dirty = 0;
}

s32 psz_ov14_poll_save_page_switch(void) {
    s32 target = -1;
    if (g_pending_save_page >= 0 && g_pending_save_page < 5) {
        target = g_pending_save_page;
        g_pending_save_page = -1;
    } else if (FUN_020bbf6c(512u)) { /* L shoulder -> previous page */
        target = (g_save_page + 4) % 5;
    } else if (FUN_020bbf6c(256u)) { /* R shoulder -> next page */
        target = (g_save_page + 1) % 5;
    }
    if (target >= 0 && target != g_save_page) {
        g_save_page = target;
        return 1;
    }
    return 0;
}

extern int   DAT_020fa984;
extern void *DAT_0211a530;
extern void *FUN_020873a8(void *);
extern void  FUN_02087604(int);
extern void  FUN_020c47ec(int, int, const void *, int, int, void (*)(int));
extern int   FUN_020c4848(void);
extern int   FUN_020c49e8(int, void *);
extern int   FUN_020c4ec8(void);
extern void  FUN_020a0e1c(void);
extern void  FUN_02086ecc(void *, int);
extern void  FUN_02086edc(void *);
extern void  FUN_02086f80(void *);
extern void  FUN_02086ff0(void *);
extern void *FUN_020ba8bc(u32, int);
extern void  FUN_020ba8c4(void *);
extern void  FUN_020655d8(void *, void *, u32);
extern int   FUN_020c4870(int, void *, int);
extern int   FUN_02087150(void *);

static int g_joint_trunk_loaded = 0;

void psz_ensure_joint_trunk_loaded(void) {
    u8 *sm = (u8 *)DAT_0211a530;
    if (!g_joint_trunk_loaded && sm && *(int *)(sm + 52) == 0 && FUN_020c4848()) {
        if (FUN_02087150(sm)) {
            g_joint_trunk_loaded = 1;
        }
    }
}

static const u32 k_psz_ext_save_sizes[35] = {
    /* Retail blocks 2..11 (exact offsets 0x028d0..0x0e233) */
    0x0b78u, 0x0b78u,
    0x0d74u, 0x0d74u, 0x0d74u,
    0x0d74u, 0x0d74u, 0x0d74u,
    0x3c50u, 0x151cu,
    /* Block 12: exact pad so block 13 begins at 0x10000 (keeps 0..64 KiB pure retail!) */
    0x1dc4u,
    /* Blocks 13..36: Pages 1..4 (Slots 4..15), 3 primary + 3 backup per page */
    0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u,
    0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u,
    0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u,
    0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u, 0x0d74u
};

static int psz_char_save_block(int base, int slot) {
    if (g_save_page <= 0) return base + slot;
    return ((base == 7) ? 16 : 13) + (g_save_page - 1) * 6 + slot;
}

void FUN_02086db4(void) {
    DAT_020fa984 = -1;
    if (!DAT_0211a530) {
        void *p = FUN_020ba894(0x1938u);
        if (p) p = FUN_020873a8(p);
        DAT_0211a530 = p;
    }
    FUN_020c47ec(0x1e, 0x1001, k_psz_ext_save_sizes, 35, 0x30000, FUN_02087604);
}

extern u32 *DAT_0211ceec;

int FUN_02086e48(char *s, int slot) {
    if (slot >= 0 && slot < 3 && *(int *)(s + 52) == 0 && FUN_020c4848()) {
        int pri = psz_char_save_block(4, slot);
        int bak = psz_char_save_block(7, slot);
        /* Ensure Joint Trunk (blocks 2/3, s+0xdb0) is loaded from psz_save.sav once on boot! */
        if (!g_joint_trunk_loaded && FUN_02087150(s)) {
            g_joint_trunk_loaded = 1;
        }
        /* Clear any stale save-manager error status from Joint Trunk check before primary read (#100). */
        if (DAT_0211ceec) {
            DAT_0211ceec[6] = 0u;
        }
        if (FUN_020c49e8(pri, s + 60)) {
            *(int *)(s + 56) = slot;
            FUN_020a0e1c();
            FUN_02086ecc(s, *(short *)(s + 24));
        } else if (FUN_020c4ec8() == 102 && FUN_020c49e8(bak, s + 60)) {
            *(int *)(s + 56) = slot;
            FUN_020a0e1c();
            FUN_02086ecc(s, *(short *)(s + 24));
        } else {
            FUN_0206557c(0, s + 60, 3444u);
            FUN_02086edc(s + 60);
            *(int *)(s + 56) = slot;
        }
        return 1;
    }
    return 0;
}

int FUN_0208703c(char *s, int base) {
    int slot = *(int *)(s + 56);
    if (slot >= 0 && slot < 3 && FUN_020c4848()) {
        void *p;
        int blk = psz_char_save_block(base, slot);
        FUN_02086f80(s + 168);
        FUN_02086ff0(s);
        p = *(void **)(s + 6440);
        if (p) {
            FUN_020ba8c4(p);
            *(void **)(s + 6440) = (void *)0;
        }
        *(void **)(s + 6440) = FUN_020ba8bc(3444u, 16);
        p = *(void **)(s + 6440);
        if (p) {
            FUN_020655d8(s + 60, p, 3444u);
            if (FUN_020c4870(blk, *(void **)(s + 6440), 0)) return 1;
            p = *(void **)(s + 6440);
            if (p) {
                FUN_020ba8c4(p);
                *(void **)(s + 6440) = (void *)0;
            }
        }
    }
    return 0;
}

__attribute__((export_name("psz_port_set_control_opts")))
void psz_port_set_control_opts(s32 confirm_south, s32 live_menu_walk) {
    g_confirm_south = confirm_south ? 1 : 0;
    g_live_menu_walk = live_menu_walk ? 1 : 0;
}

__attribute__((export_name("psz_port_set_extra_btns")))
void psz_port_set_extra_btns(u32 mask) {
    if ((mask & 1u) != 0u && (g_extra_btns_prev & 1u) == 0u) {
        g_dodge_pending = 6; /* buffer L2/Shift tap across 30/60Hz tick boundary */
    }
    if ((mask & 2u) != 0u && (g_extra_btns_prev & 2u) == 0u) {
        g_interact_pending = 6; /* dedicated PC 'E' interact/pickup pulse */
    }
    g_extra_btns = mask;
    g_extra_btns_prev = mask;
}

__attribute__((export_name("psz_port_set_analog")))
void psz_port_set_analog(s32 lx, s32 ly, s32 rx) {
    if (lx < -127) lx = -127; else if (lx > 127) lx = 127;
    if (ly < -127) ly = -127; else if (ly > 127) ly = 127;
    if (rx < -127) rx = -127; else if (rx > 127) rx = 127;
    /* Radial deadzone + generous cardinal angular snap (~22.8 deg N/S, ~19.8 deg E/W)
     * with smooth cone remapping outside the snap zone so pushing straight forward on
     * DualSense / Xbox / Switch / Vita sticks walks dead-straight with zero camera wobble. */
    if (lx * lx + ly * ly < 26 * 26) {
        lx = 0;
        ly = 0;
    } else {
        s32 ax = lx < 0 ? -lx : lx;
        s32 ay = ly < 0 ? -ly : ly;
        if (ay >= ax) {
            s32 xcone = (ay * 42) / 100; /* tan(22.8 deg) */
            if (xcone < 26) xcone = 26;
            if (ax <= xcone) {
                lx = 0;
            } else {
                s32 span = ay - xcone;
                s32 rem  = ax - xcone;
                s32 out  = (span > 0) ? ((rem * ay) / span) : rem;
                if (out > 127) out = 127;
                lx = (lx > 0) ? out : -out;
            }
        } else {
            s32 ycone = (ax * 36) / 100; /* tan(19.8 deg) */
            if (ycone < 26) ycone = 26;
            if (ay <= ycone) {
                ly = 0;
            } else {
                s32 span = ax - ycone;
                s32 rem  = ay - ycone;
                s32 out  = (span > 0) ? ((rem * ax) / span) : rem;
                if (out > 127) out = 127;
                ly = (ly > 0) ? out : -out;
            }
        }
    }
    g_analog_lx = lx;
    g_analog_ly = ly;
    g_analog_rx = (rx >= 24 || rx <= -24) ? rx : 0;
}

__attribute__((export_name("psz_port_set_camera_opts")))
void psz_port_set_camera_opts(s32 auto_follow, s32 rstick_sens) {
    g_cam_auto_follow = auto_follow ? 1 : 0;
    if (rstick_sens < 50) rstick_sens = 50;
    else if (rstick_sens > 200) rstick_sens = 200;
    g_cam_rstick_sens = (int)rstick_sens;
}

void psz_port_request_options(void) {
    g_port_options_request = 1;
}

__attribute__((export_name("psz_port_consume_options_request")))
s32 psz_port_consume_options_request(void) {
    s32 r = (s32)g_port_options_request;
    g_port_options_request = 0;
    return r;
}

static int analog_isqrt(int n) {
    int r = 0, bit = 1 << 14;
    if (n <= 0) return 0;
    while (bit > n) bit >>= 2;
    while (bit != 0) {
        if (n >= r + bit) { n -= r + bit; r = (r >> 1) + bit; }
        else              { r >>= 1; }
        bit >>= 2;
    }
    return r;
}

extern int  FUN_020bbfa8(unsigned int);
extern u16  FUN_0205c9e4(int y, int x);
extern int  FUN_020390f4(void *);
extern int  FUN_02039140(void *, int, unsigned int, int);
extern void FUN_020712e8(void *);

/* Override 0x0203d388: Player movement heading from camera yaw + input.
 * Uses true 360-degree FX_Atan2Idx(lx, ly) when left stick exceeds deadzone,
 * falling back to authentic 8-way D-pad angles when using D-pad / keyboard. */
u16 FUN_0203d388(void *unused, int direction) {
    char *m = *(char **)DAT_02108c84;
    (void)unused;
    if (m != 0) {
        char *o = ((char **)(m + 64))[*(u32 *)(m + 100)];
        if (o != 0) {
            u32 angle = ((u32 (*)(void *))(*(void ***)o)[4])(o);
            int lx = g_analog_lx;
            int ly = g_analog_ly;
            if (lx * lx + ly * ly >= 24 * 24) {
                return (u16)(angle + (u32)FUN_0205c9e4(lx, ly));
            }
            switch (direction) {
            case 16: {
                u32 res;
                if (FUN_020bbfa8(64)) res = angle - 0xa000u;
                else if (FUN_020bbfa8(128)) res = angle - 0xe000u;
                else res = angle - 0xc000u;
                return (u16)res;
            }
            case 32: {
                u32 res;
                if (FUN_020bbfa8(64)) res = angle - 0x6000u;
                else if (FUN_020bbfa8(128)) res = angle - 0x2000u;
                else res = angle - 0x4000u;
                return (u16)res;
            }
            case 64:
                return (u16)(angle - 0x8000u);
            case 128:
                return (u16)angle;
            }
        }
    }
    return 0u;
}

/* Override 0x0206f0dc: Player locomotion speed & run state.
 * Smoothly scales local player's movement velocity by left-stick deflection
 * (35% gentle walk at deadzone edge -> 100% full run at >=82% deflection),
 * while preserving 100% native speed for D-pad / keyboard and NPCs. */
void FUN_0206f0dc(u8 *self, u32 value, int speed) {
    if (self && self == (u8 *)DAT_02108d04) {
        int lx = g_analog_lx;
        int ly = g_analog_ly;
        int r2 = lx * lx + ly * ly;
        if (r2 >= 24 * 24) {
            int mag = analog_isqrt(r2);
            if (mag < 104) {
                int scale256 = 90 + ((mag - 24) * 166) / 80;
                if (scale256 < 90) scale256 = 90;
                if (scale256 > 256) scale256 = 256;
                speed = (speed * scale256) >> 8;
            }
        }
    }
    *(int *)(self + 0x100) = speed;
    if ((*(u32 *)(self + 0xf8) & 0x4000u) != 0u) {
        *(int *)(self + 0x100) >>= 1;
    }
    *(u16 *)(self + 0xc2) = (u16)value;
    if (*(u32 *)(self + 0x240) != 3u && !FUN_020390f4(self)) {
        if (FUN_02039140(self, 2, *(u32 *)(self + 0xd4), 4)) {
            *(u32 *)(self + 0x240) = 3u;
            self[0x245] = 1;
            self[0x246] = 1;
        }
    }
    ((s8 *)self)[0x1ff] = -1;
}

/* Forward declaration for #69 Live Menu Walk camera/halt helpers */
static int psz_hud_allows_live_walk(void);

/* Override 0x0207137c: Main 3D Gameplay Camera (Dairon City & Fields).
 * Preserves authentic L-snap & X+L/R camera controls while adding smooth
 * proportional right-stick horizontal orbit (left/right). */
void FUN_0207137c(u8 *self) {
    u32 *flags_p     = (u32 *)(self + 120);
    u16 *yaw_p       = (u16 *)(self + 130);
    u16 *refYaw_p    = (u16 *)(self + 134);
    s32 *state_p     = (s32 *)(self + 136);
    u32 *timer_p     = (u32 *)(self + 140);
    u16 *targetYaw_p = (u16 *)(self + 144);
    s32 *limit_p     = (s32 *)(self + 148);
    void (**vt)(void *) = *(void (***)(void *))self;
    int rx = g_analog_rx;
    int manual_cam = 0;
    int cam_locked = (((*flags_p) & 2u) != 0u) && !psz_hud_allows_live_walk();

    FUN_020712e8(self);

    if (psz_inline_shop_cam_active() || psz_inline_npc_active()) {
        vt[30](self);
        return;
    }

    if (!cam_locked && (rx >= 18 || rx <= -18)) {
        int mag = (rx > 0) ? (rx - 18) : (-rx - 18);
        int max_step = (psz_host_fps_mode() == 60u) ? 512 : 1024;
        int step = (mag * max_step * g_cam_rstick_sens) / (109 * 100);
        if (step < 32) step = 32;
        *state_p = 0;
        *timer_p = 0u;
        if (rx > 0) *yaw_p = (u16)(*yaw_p - (u16)step);
        else        *yaw_p = (u16)(*yaw_p + (u16)step);
        *targetYaw_p = *yaw_p;
        g_cam_manual_cooldown = (psz_host_fps_mode() == 60u) ? 60 : 30;
        manual_cam = 1;
    } else if (g_cam_manual_cooldown > 0) {
        g_cam_manual_cooldown--;
    }

    switch (*state_p) {
    case 1: {
        if (*timer_p > 10u && !cam_locked) {
            if (!FUN_020bbfa8(512)) {
                if (FUN_020bbfa8(16) || FUN_020bbfa8(32) || FUN_020bbfa8(64) || FUN_020bbfa8(128) || FUN_020bbfa8(1024))
                    vt[20](self);
            } else if (FUN_020bbfa8(1024)) {
                vt[20](self);
            }
        }
        {
            int delta = (int)(*targetYaw_p) - (int)(*yaw_p);
            if (delta > 32768) delta = -(65536 - delta);
            else if (delta < -32768) delta += 65536;
            if (delta > 256 || delta < -256) {
                *yaw_p = (u16)(*yaw_p + (delta >> 3));
            } else {
                *yaw_p = *targetYaw_p;
                *state_p = 0;
            }
        }
        (*timer_p)++;
        break;
    }
    case 0:
        if (!cam_locked) {
            if (!FUN_020bbfa8(256) && !FUN_020bbfa8(512)) {
                if (g_cam_auto_follow && ((*flags_p) & 1u) && !manual_cam && g_cam_manual_cooldown == 0) {
                    int target = (int)(*refYaw_p) + 32768;
                    int delta = target - (int)(*yaw_p);
                    if (delta > 32768) delta = -(65536 - delta);
                    else if (delta < -32768) delta += 65536;
                    if ((u16)delta != 32768u) {
                        int lim = *limit_p;
                        if (delta > lim) *yaw_p = (u16)(*yaw_p + (int)(((u32)lim << 15) >> 16));
                        else if (delta < -lim) *yaw_p = (u16)(*yaw_p - (int)(((u32)lim << 15) >> 16));
                        else *yaw_p = (u16)target;
                    }
                }
            } else if (!FUN_020bbfa8(1024) && FUN_020bbfa8(512)) {
                int delta = (int)(*targetYaw_p) - (int)(*yaw_p);
                if (delta > 32768) delta = -(65536 - delta);
                else if (delta < -32768) delta += 65536;
                if (delta > 256 || delta < -256) {
                    *yaw_p = (u16)(*yaw_p + (delta >> 3));
                } else {
                    *yaw_p = *targetYaw_p;
                }
            }
        }
        *timer_p = 0u;
        break;
    default:
        *timer_p = 0u;
        break;
    }
    vt[30](self);
}

/* Override 0x020adb08: Player action/combat input tick with direct L2 Dodge Roll.
 * Allows triggering authentic dodge roll (FUN_0208f690 -> FUN_0206f1e0, with full
 * i-frames, directional heading, safe-zone check, and netplay sync) from L2 / LT / Shift
 * without requiring Dodge Roll to occupy a slot on the 6-slot Action Palette. */
extern u32  FUN_02035b60(u32);
extern int  FUN_0203d27c(void *);
extern int  FUN_020ae168(void *);
extern int  FUN_0203b41c(void *);
extern int  FUN_02038774(void *);
extern int  FUN_020bbf6c(u32);
extern int  FUN_0203b6c4(void *);
extern int  FUN_0203d2a4(void *);
extern void FUN_020add24(void *);
extern void FUN_020472bc(void *);
extern void FUN_020ad2c4(void *);
extern void FUN_020acdcc(void *);
extern void FUN_0203e038(void *);
extern void FUN_020ad660(void *);
extern void FUN_02049138(void *, int);
extern void FUN_02049228(void *);
extern int  FUN_0208f690(void *, int, int, int);
extern void FUN_02077cd8(void *, u32, int, int);
extern int  FUN_02077d50(void *);
extern void *FUN_0204f3b8(void);
extern int  FUN_0204f464(void *);
extern void FUN_0204f4d4(void *);
extern int  FUN_020b491c(void);
extern void FUN_02033400(void *, int);
extern int  FUN_0208f2f8(void *);
extern int  FUN_020ad974(void *, int);
extern int  FUN_020ac93c(void *, int, int);
extern void *FUN_020ac3b4(void *, int);
extern void *FUN_02052630(void *, int);
extern void *FUN_020335fc(void *);
extern u8   *FUN_020384a4(void *, int);
extern int  FUN_020bbf80(u32);
extern void FUN_020acd18(void *);
extern void FUN_020acc34(void *, int);
extern void FUN_020accb8(void *, int, int);
extern void FUN_020accf8(void *);
extern void FUN_020947a0(void *);
extern void FUN_020947f4(void *);
extern void FUN_020946a0(void *);
extern void FUN_020aca34(void *, int, int);
extern int  FUN_020ada74(void *);
extern int  FUN_020acb2c(void *, int, int);
extern void FUN_02094a10(void *, int);
extern void *DAT_02108c68;

/* Override 0x02077bcc / 0x02077bec: Sync contextual Talk/PickUp/Check icon
 * on the Action Palette to South (slot 1, Xbox A / PS X) when Western Standard
 * (g_confirm_south == 1) is active, or East (slot 0, DS A) in Japanese/Nintendo mode! */
void FUN_02077bcc(char *self) {
    int target = g_confirm_south ? 1 : 0;
    u32 cur;
    if (g_ctx_slot >= 0 && g_ctx_slot != target) {
        u32 saved = *(u32 *)(self + 0x108);
        if (saved && *(u32 *)(self + 0xd8 + g_ctx_slot * 8 + 4) == 0u) {
            FUN_02077cd8(self, saved, 0, g_ctx_slot);
            *(u32 *)(self + 0x108) = 0u;
        }
        g_ctx_slot = -1;
    }
    cur = *(u32 *)(self + 0xd8 + target * 8 + 4);
    if (cur != 0u) *(u32 *)(self + 0x108) = cur;
    FUN_02077cd8(self, 0u, 0, target);
    g_ctx_slot = target;
}

void FUN_02077bec(char *self) {
    int slot = (g_ctx_slot >= 0) ? g_ctx_slot : 0;
    u32 saved = *(u32 *)(self + 0x108);
    if (saved != 0u && *(u32 *)(self + 0xd8 + slot * 8 + 4) == 0u) {
        FUN_02077cd8(self, saved, 0, slot);
        *(u32 *)(self + 0x108) = 0u;
    }
    g_ctx_slot = -1;
}

/* Helper: try contextual interact (NPC Talk / Facility / Item Pickup) for South or PC 'E'. */
static int psz_try_contextual_interact(u8 *s, int blocked) {
    u8 *sub = (u8 *)FUN_020ac3b4(s, 3);
    int v = FUN_02077d50(FUN_02077930());
    if ((s8)s[0xd8f] == 0 && *(u32 *)(s + 0x264) > 15u &&
        ((sub != (u8 *)0 && sub[0x110] != 0) || FUN_0204f464(FUN_0204f3b8()) != 0 || FUN_020b491c() != 0)) {
        if (v == 0) {
            if (FUN_0204f464(FUN_0204f3b8()) != 0) {
                FUN_0204f4d4(FUN_0204f3b8());
                *(u32 *)(s + 0x250) |= 2u;
                *(u32 *)(s + 0x264) = 0u;
                return 1;
            }
            if (FUN_020b491c() != 0) {
                FUN_02033400(DAT_02108c68, 8);
                return 1;
            }
            if (FUN_0208f2f8(s) != 0) {
                void (**vt)(void *) = *(void (***)(void *))s;
                if (vt && vt[50]) vt[50](s);
                *(u32 *)(s + 0x264) = 0u;
                return 1;
            }
        }
    }
    (void)blocked;
    return 0;
}

/* Override 0x020acdcc: Player field combat/movement/interact dispatch.
 * - Supports Western Standard (g_confirm_south == 1): South (DS B / Xbox A / PS X)
 *   performs contextual NPC Talk / Item Pickup / Object Check (synced to South palette icon),
 *   falling back to Palette Slot 1 when no contextual target is in range, while East (DS A)
 *   performs Palette Slot 0.
 * - Supports dedicated PC 'E' interact/pickup button (g_interact_pending, extra_btns bit 1).
 * - Supports Japanese / Nintendo Standard (g_confirm_south == 0) 100% identically to retail. */
void FUN_020acdcc(void *s_ptr) {
    u8 *S = (u8 *)s_ptr;
    void *slot;
    void *entry;
    void *object;
    u8 *info;
    int flag;
    int alternate;
    int blocked;
    int idle;
    int (*query_fn)(void *) = ((int (**)(void *))(*(void ***)S))[49];
    int qval = query_fn ? query_fn(S) : 0;

    FUN_02077d50(FUN_02077930());
    slot = FUN_020ac3b4(S, 3);
    flag = ((*(u32 *)(S + 248)) & 2048u) != 0u;
    alternate = 0;
    if (qval) {
        if (S[385] == 8u || S[385] == 11u) alternate = 1;
    }
    blocked = (flag || alternate) ? 1 : 0;
    idle = 0;

    /* Dedicated PC 'E' Interact/Pickup pulse (never triggers combat attack if nothing nearby) */
    if (!flag && g_interact_pending > 0) {
        g_interact_pending--;
        if (FUN_0204f464(FUN_0204f3b8())) {
            FUN_0204f4d4(FUN_0204f3b8());
            *(u32 *)(S + 612) = 0u;
            g_interact_pending = 0;
            return;
        }
        if (FUN_020b491c()) {
            FUN_02033400(DAT_02108c68, 8);
            g_interact_pending = 0;
            return;
        }
        if (FUN_0208f2f8(S)) {
            g_interact_pending = 0;
            return;
        }
    } else if (flag) {
        g_interact_pending = 0;
    }

    /* Native DS X (1024) secondary contextual interact */
    if (!flag && FUN_020bbf6c(1024u)) {
        if (FUN_0204f464(FUN_0204f3b8())) {
            FUN_0204f4d4(FUN_0204f3b8());
            *(u32 *)(S + 612) = 0u;
            return;
        }
        if (FUN_020b491c()) {
            FUN_02033400(DAT_02108c68, 8);
            return;
        }
        if (FUN_0208f2f8(S)) {
            return;
        }
    } else if (!flag && FUN_020bbfa8(1024u)) {
        if (FUN_0204f464(FUN_0204f3b8())) {
            if (*(u32 *)(S + 612) > 8u) {
                FUN_0204f4d4(FUN_0204f3b8());
                *(u32 *)(S + 612) = 0u;
                return;
            }
        } else {
            if (slot) {
                entry = FUN_02052630(slot, 0);
                if (entry) {
                    object = FUN_020335fc(*(void **)((u8 *)entry + 64));
                    if (object && *(s32 *)((u8 *)object + 12) == 1 && FUN_0208f2f8(S)) {
                        return;
                    }
                }
                *(u32 *)(S + 612) = 6u;
            } else {
                *(u32 *)(S + 612) = 6u;
            }
        }
    }

    if (S[658] < 15u && !qval) {
        u16 v = *(u16 *)(S + 192);
        *(u16 *)(S + 318) = v;
        *(u16 *)(S + 194) = v;
        *(u16 *)(S + 316) = v;
    } else {
        int handled = 0;
        if (g_confirm_south) {
            /* Western Standard: South (bit 2, slot 1) = Contextual Interact first, else Slot 1;
             * East (bit 1, slot 0) = Slot 0 directly! */
            if (!blocked && FUN_020bbf6c(2u) && psz_try_contextual_interact(S, blocked)) {
                handled = 1;
            } else if (!blocked && FUN_020bbf6c(1u) && FUN_020ac93c(S, 0, 0)) {
                handled = 1;
            } else if (!blocked && FUN_020bbf80(1u) && *(u32 *)(S + 612) > 15u && FUN_020ac93c(S, 0, 1)) {
                handled = 1;
            } else if (*(u16 *)(S + 598) > 9u && !blocked && FUN_020bbf6c(2u) && FUN_020ac93c(S, 1, 0)) {
                handled = 1;
            } else if (*(u16 *)(S + 598) > 9u && !FUN_020bbfa8(1024u) && !blocked && FUN_020bbf80(2u) && FUN_020ac93c(S, 1, 1)) {
                handled = 1;
            } else if (!blocked && FUN_020bbf6c(2048u) && FUN_020ac93c(S, 2, 0)) {
                handled = 1;
            } else if (!blocked && FUN_020bbf80(2048u) && !FUN_020bbfa8(1024u) && FUN_020ac93c(S, 2, 1)) {
                handled = 1;
            }
        } else {
            /* Japanese / Nintendo Standard: 100% vanilla retail DS A (bit 1) = Contextual Interact + Slot 0 */
            if ((!blocked && FUN_020bbf6c(1u) && FUN_020ad974(S, blocked)) ||
                (!blocked && FUN_020bbf80(1u) && *(u32 *)(S + 612) > 15u && FUN_020ac93c(S, 0, 1)) ||
                (*(u16 *)(S + 598) > 9u && !blocked && FUN_020bbf6c(2u) && FUN_020ac93c(S, 1, 0)) ||
                (*(u16 *)(S + 598) > 9u && !FUN_020bbfa8(1024u) && !blocked && FUN_020bbf80(2u) && FUN_020ac93c(S, 1, 1)) ||
                (!blocked && FUN_020bbf6c(2048u) && FUN_020ac93c(S, 2, 0)) ||
                (!blocked && FUN_020bbf80(2048u) && !FUN_020bbfa8(1024u) && FUN_020ac93c(S, 2, 1))) {
                handled = 1;
            }
        }

        if (!handled) {
            if ((s8)S[3613]) {
                FUN_020acd18(S);
            } else if (FUN_020bbf6c(16u)) {
                FUN_020acc34(S, 16);
            } else if (FUN_020bbfa8(16u)) {
                FUN_020accb8(S, 16, 2);
            } else if (FUN_020bbf80(16u)) {
                FUN_020accf8(S);
            } else if (FUN_020bbf6c(32u)) {
                FUN_020acc34(S, 32);
            } else if (FUN_020bbfa8(32u)) {
                FUN_020accb8(S, 32, 2);
            } else if (FUN_020bbf80(32u)) {
                FUN_020accf8(S);
            } else if (FUN_020bbf6c(64u)) {
                FUN_020acc34(S, 64);
            } else if (FUN_020bbfa8(64u)) {
                FUN_020accb8(S, 64, 1);
            } else if (FUN_020bbf80(64u)) {
                FUN_020accf8(S);
            } else if (FUN_020bbf6c(128u)) {
                FUN_020acc34(S, 128);
            } else if (FUN_020bbfa8(128u)) {
                FUN_020accb8(S, 128, 1);
            } else if (FUN_020bbf80(128u)) {
                FUN_020accf8(S);
            } else if (g_analog_lx * g_analog_lx + g_analog_ly * g_analog_ly >= 26 * 26) {
                FUN_020accb8(S, 0, 2);
            } else {
                if (*(u16 *)(S + 636) && !FUN_0203b6c4(S)) {
                    FUN_020947a0(S);
                } else if ((S[385] == 6u || S[385] == 10u) && qval == 1) {
                    FUN_020947f4(S);
                } else {
                    FUN_020946a0(S);
                }
                {
                    u16 v = *(u16 *)(S + 192);
                    *(u16 *)(S + 318) = v;
                    *(u16 *)(S + 194) = v;
                    *(u16 *)(S + 316) = v;
                }
                idle = 1;
            }
        }
    }

    if (alternate && (info = FUN_020384a4(S, 14)) != (u8 *)0) {
        u32 talk_btn = g_confirm_south ? 2u : 1u;
        if (FUN_020bbf6c(talk_btn) && FUN_0204f464(FUN_0204f3b8())) {
            FUN_0204f4d4(FUN_0204f3b8());
            *(u32 *)(S + 592) |= 2u;
            *(u32 *)(S + 612) = 0u;
        } else if ((info[0] < S[658] || idle == 1) && FUN_020bbf6c(1u)) {
            FUN_020aca34(S, 0, 0);
            S[658] = 0u;
        } else if (FUN_020bbf80(1u)) {
            FUN_020aca34(S, 0, 1);
        } else if ((info[0] < S[658] || idle == 1) && *(u16 *)(S + 598) > 9u && FUN_020bbf6c(2u)) {
            FUN_020aca34(S, 1, 0);
            S[658] = 0u;
        } else if (*(u16 *)(S + 598) > 9u && FUN_020bbf80(2u)) {
            FUN_020aca34(S, 1, 1);
        } else if ((info[0] < S[658] || idle == 1) && FUN_020bbf6c(2048u)) {
            FUN_020aca34(S, 2, 0);
            S[658] = 0u;
        } else if (FUN_020bbf80(2048u)) {
            FUN_020aca34(S, 2, 1);
        }
    }

    if (S[658] < 255u) S[658]++;
    (*(u32 *)(S + 612))++;
}

/* Helper: Dairon City / Safe-Zone contextual interact (NPC Talk / Facility / Object Check)
 * matching FUN_020ada74 without falling through to Palette Slot 0. */
static int psz_try_city_interact(u8 *self) {
    int state = FUN_02077d50(FUN_02077930());
    if (FUN_0204f464(FUN_0204f3b8())) {
        FUN_0204f4d4(FUN_0204f3b8());
        *(u32 *)(self + 592) |= 2u;
        *(u32 *)(self + 612) = 0u;
        return 1;
    }
    if (!state) {
        if (FUN_020b491c()) {
            FUN_02033400(DAT_02108c68, 8);
            return 1;
        }
        if (FUN_0208f2f8(self)) {
            *(u32 *)(self + 612) = 0u;
            return 1;
        }
    }
    return 0;
}

/* Override 0x020ad2c4: Dairon City / Safe-Zone player input dispatch.
 * - Supports Western Standard (g_confirm_south == 1): South (DS B / Xbox A / PS X)
 *   initiates NPC dialogue, Bank/Shop/Guild facilities, and city interactables first
 *   (falling back to Palette Slot 1 when nothing is nearby), while East (DS A / Xbox B)
 *   triggers Palette Slot 0 directly.
 * - Supports dedicated PC 'E' interact button (g_interact_pending).
 * - Supports Japanese / Nintendo Standard (g_confirm_south == 0) 100% identically to retail. */
void FUN_020ad2c4(void *actor) {
    u8 *self = (u8 *)actor;
    int (*query_fn)(void *) = ((int (**)(void *))(*(void ***)self))[49];
    int qval = query_fn ? query_fn(self) : 0;

    /* Dedicated PC 'E' Interact pulse in Dairon City */
    if (g_interact_pending > 0) {
        g_interact_pending--;
        if (FUN_0204f464(FUN_0204f3b8())) {
            FUN_0204f4d4(FUN_0204f3b8());
            *(u32 *)(self + 0x264) = 0u;
            g_interact_pending = 0;
            return;
        }
        if (FUN_020b491c()) {
            FUN_02033400(DAT_02108c68, 8);
            g_interact_pending = 0;
            return;
        }
        if (FUN_0208f2f8(self) == 1) {
            *(u32 *)(self + 0x264) = 0u;
            g_interact_pending = 0;
            return;
        }
    }

    /* Native DS X (0x400) secondary contextual interact */
    if (FUN_020bbf6c(0x400u)) {
        if (FUN_0204f464(FUN_0204f3b8())) {
            FUN_0204f4d4(FUN_0204f3b8());
            *(u32 *)(self + 0x264) = 0u;
            return;
        }
        if (FUN_020b491c()) {
            FUN_02033400(DAT_02108c68, 8);
            return;
        }
        if (FUN_0208f2f8(self) == 1) {
            *(u32 *)(self + 0x264) = 0u;
            return;
        }
    }

    if (g_confirm_south) {
        /* Western Standard: South (bit 2, Xbox A / PS X) = NPC Talk / Facility / Interact first, else Slot 1;
         * East (bit 1, Xbox B / PS O) = Slot 0 directly! */
        if (FUN_020bbf6c(2u) && *(u32 *)(self + 0x264) > 15u && psz_try_city_interact(self)) return;
        if (FUN_020bbf6c(1u) && *(u32 *)(self + 0x264) > 15u && FUN_020acb2c(self, 0, 0)) return;
        if (FUN_020bbf80(1u) && *(u32 *)(self + 0x264) > 15u && FUN_020acb2c(self, 0, 1)) return;
        if (FUN_020bbf6c(2u) && *(u16 *)(self + 0x256) > 9u && FUN_020acb2c(self, 1, 0)) return;
        if (FUN_020bbf80(2u) && *(u16 *)(self + 0x256) > 9u && FUN_020acb2c(self, 1, 1)) return;
        if (FUN_020bbf6c(0x800u) && FUN_020acb2c(self, 2, 0)) return;
        if (FUN_020bbf80(0x800u) && FUN_020acb2c(self, 2, 1)) return;
    } else {
        /* Japanese / Nintendo Standard: 100% vanilla retail DS A (bit 1) = NPC Talk / Facility + Slot 0 */
        if (FUN_020bbf6c(1u) && *(u32 *)(self + 0x264) > 15u && FUN_020ada74(self)) return;
        if (FUN_020bbf80(1u) && *(u32 *)(self + 0x264) > 15u && FUN_020acb2c(self, 0, 1)) return;
        if (FUN_020bbf6c(2u) && *(u16 *)(self + 0x256) > 9u && FUN_020acb2c(self, 1, 0)) return;
        if (FUN_020bbf80(2u) && *(u16 *)(self + 0x256) > 9u && FUN_020acb2c(self, 1, 1)) return;
        if (FUN_020bbf6c(0x800u) && FUN_020acb2c(self, 2, 0)) return;
        if (FUN_020bbf80(0x800u) && FUN_020acb2c(self, 2, 1)) return;
    }

    if (FUN_020bbf6c(0x10u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 6);
            else FUN_02094a10(self, 2);
        } else {
            FUN_020acc34(self, 0x10);
        }
    } else if (FUN_020bbfa8(0x10u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 6);
            else FUN_02094a10(self, 2);
        } else {
            FUN_020accb8(self, 0x10, 2);
        }
    } else if (FUN_020bbf6c(0x20u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 5);
            else FUN_02094a10(self, 1);
        } else {
            FUN_020acc34(self, 0x20);
        }
    } else if (FUN_020bbfa8(0x20u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 5);
            else FUN_02094a10(self, 1);
        } else {
            FUN_020accb8(self, 0x20, 2);
        }
    } else if (FUN_020bbf6c(0x40u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 4);
            else FUN_02094a10(self, 0);
        } else {
            FUN_020acc34(self, 0x40);
        }
    } else if (FUN_020bbfa8(0x40u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 4);
            else FUN_02094a10(self, 0);
        } else {
            FUN_020accb8(self, 0x40, 1);
        }
    } else if (FUN_020bbf6c(0x80u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 7);
            else FUN_02094a10(self, 3);
        } else {
            FUN_020acc34(self, 0x80);
        }
    } else if (FUN_020bbfa8(0x80u)) {
        if (FUN_020bbfa8(0x200u)) {
            if (FUN_020bbfa8(0x100u)) FUN_02094a10(self, 7);
            else FUN_02094a10(self, 3);
        } else {
            FUN_020accb8(self, 0x80, 1);
        }
    } else if (g_analog_lx * g_analog_lx + g_analog_ly * g_analog_ly >= 26 * 26) {
        FUN_020accb8(self, 0, 2);
    } else {
        if (*(u16 *)(self + 0x27c) && !FUN_0203b6c4(self)) FUN_020947a0(self);
        else if ((self[0x181] == 6u || self[0x181] == 10u) && qval == 1) FUN_020947f4(self);
        else FUN_020946a0(self);
        if (qval == 1) {
            u16 v = *(u16 *)(self + 0xc0);
            *(u16 *)(self + 0x13e) = v;
            *(u16 *)(self + 0xc2) = v;
        }
        ((s8 *)self)[0x1ff] = -1;
    }
    (*(u32 *)(self + 0x264))++;
}

/* Override 0x0203d010: Stop player movement/animation on HUD lock.
 * When #69 Live Menu Walk is active and the player is pushing the left stick inside
 * a non-modal gameplay menu, allow locomotion to continue uninterrupted! */
void FUN_0203d010(char *self) {
    u32 state;
    if (!self) return;
    if (self == (char *)DAT_02108d04 && psz_hud_allows_live_walk() &&
        (g_analog_lx * g_analog_lx + g_analog_ly * g_analog_ly >= 26 * 26)) {
        return;
    }
    state = *(u32 *)(self + 0x240);
    if (state < 9u && state != 0u && state != 4u) {
        FUN_020946a0(self);
    }
}

/* Helper for #69 (Live Menu Movement): returns 1 if current open HUD is a non-modal
 * gameplay menu where PSO/PSU-style left-analog locomotion is allowed while D-Pad
 * navigates the menu. Modal screens (Save 12, NPC Dialog 14/15, Death 16, Shop 19) stay locked. */
static int psz_hud_allows_live_walk(void) {
    u8 *gsm;
    s32 *hm;
    s32 hud_id;
    if (!g_live_menu_walk) return 0;
    if (psz_inline_shop_cam_active() || psz_inline_npc_active()) return 0;
    gsm = (u8 *)FUN_0200d16c();
    if (!gsm || *(s32 *)(gsm + 12) != 1) return 0;
    hm = (s32 *)FUN_02072af0();
    if (!hm) return 0;
    hud_id = hm[2];
    switch (hud_id) {
    case 1:  /* Start Menu */
    case 3:  /* Action Palette */
    case 4:  /* Items */
    case 5:  /* Equip */
    case 6:  /* Mags */
    case 8:  /* Quest Info */
    case 9:  /* Quest */
    case 11: /* Techs */
    case 13: /* System */
    case 17: /* Party */
        return 1;
    default:
        return 0;
    }
}

/* Override 0x020a4354: Returns 1 while a menu HUD is open that normally locks
 * player physics integration (FUN_0203d55c sets 0xf8 |= 1 and FUN_020397d4 skips
 * velocity integration while 0xf8 & 1 is set!).
 * When #69 Live Menu Walk is enabled in a non-modal gameplay menu, return 0 so
 * player locomotion + collision stay 100% live while D-Pad navigates the menu! */
int FUN_020a4354(void) {
    s32 *hm;
    if (psz_hud_allows_live_walk()) return 0;
    hm = (s32 *)FUN_02072af0();
    if (!hm) return 0;
    switch (hm[2]) {
    case 1: case 3: case 4: case 5: case 6:
    case 8: case 9: case 11: case 12: case 13:
    case 17: case 18:
        return 1;
    default:
        return 0;
    }
}

static int psz_try_direct_dodge(u8 *s) {
    u32 state;
    u16 dir;
    if (g_dodge_pending <= 0) return 0;
    g_dodge_pending--;
    if (!s || s != (u8 *)DAT_02108d04) return 0;
    if ((*(u32 *)(s + 248) & 2048u) != 0u) return 0;
    state = *(u32 *)(s + 0x240);
    if (state == 15u || state == 14u || state == 16u || FUN_020390f4(s)) return 0;

    /* Compute desired roll heading from left stick -> D-pad -> current facing */
    if (g_analog_lx * g_analog_lx + g_analog_ly * g_analog_ly >= 24 * 24) {
        dir = FUN_0203d388(s, 0);
    } else if (FUN_020bbfa8(16u)) {
        dir = FUN_0203d388(s, 16);
    } else if (FUN_020bbfa8(32u)) {
        dir = FUN_0203d388(s, 32);
    } else if (FUN_020bbfa8(64u)) {
        dir = FUN_0203d388(s, 64);
    } else if (FUN_020bbfa8(128u)) {
        dir = FUN_0203d388(s, 128);
    } else {
        dir = *(u16 *)(s + 192);
    }
    *(u16 *)(s + 316) = dir;

    /* Exact FUN_0208f09c pre-action cleanup */
    *(u16 *)(s + 0x254) = 0u;
    if (*(void **)(s + 0x294) != (void *)0) {
        FUN_02049138(*(void **)(s + 0x294), 0);
        FUN_02049228(*(void **)(s + 0x294));
    }
    s[0x258] = 0u;
    s[0x259] = 0u;
    s[0x25a] = 0u;
    s[0x25b] = 0u;
    s[0x1fd] = 1u;
    s[0x1fe] = 1u;
    *(u32 *)(s + 0xf8) &= ~0x400000u;

    g_dodge_pending = 0;
    return FUN_0208f690(s, 0, 0, 0);
}

extern void FUN_0208d7e4(void *, u32, u32, u32, u32);

/* Retail FUN_0203e228 (Player AddExp + LevelUp) with optional local-only dev EXP multiplier */
u32 FUN_0203e228(char *s, u32 amount) {
    u8 *prof = (u8 *)FUN_020870c4(FUN_02086e3c());
    if (!prof) return 0u;
    u8 *record = prof + 44;
    if (!g_dev_raw_exp_bypass && g_dev_exp_mult > 1u && amount > 0u) {
        u64 scaled = (u64)amount * (u64)g_dev_exp_mult;
        if (scaled > 0x60f90au) scaled = 0x60f90au;
        amount = (u32)scaled;
    }
    u32 exp = *(u32 *)record + amount;
    if (exp > 0x60f90au) exp = 0x60f90au;
    *(u32 *)record = exp;
    u32 changed = 0u;
    while (*(u32 *)record >= *(u32 *)(record + 4)) {
        if (record[42] >= 100u) break;
        record[42] = (u8)(record[42] + 1u);
        if (s) {
            void (**vt)(void *) = *(void (***)(void *))s;
            if (vt && vt[65]) vt[65](s);
            *(u16 *)(s + 334) = *(u16 *)(record + 12);
            *(u16 *)(s + 336) = *(u16 *)(record + 14);
        }
        changed = (u32)record[42];
    }
    if (changed && s) {
        FUN_0208d7e4(s + 588, *(u32 *)(s + 252), (u32)record[42], 0u, 16u);
    }
    return changed;
}

__attribute__((export_name("psz_port_set_dev_opts")))
void psz_port_set_dev_opts(u32 exp_mult, u32 god_mode, u32 inf_pp) {
    if (exp_mult < 1u) exp_mult = 1u;
    if (exp_mult > 100u) exp_mult = 100u;
    g_dev_exp_mult = exp_mult;
    g_dev_god_mode = god_mode ? 1 : 0;
    g_dev_inf_pp   = inf_pp ? 1 : 0;
}

__attribute__((export_name("psz_port_dev_action")))
u32 psz_port_dev_action(u32 action) {
    void *sm = FUN_02086e3c();
    u8 *prof = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
    char *pl = (char *)DAT_02108d04;
    if (!prof) return 0u;
    if (action == 1u || action == 2u) {
        /* 1 = +1 Level, 2 = +5 Levels using real FUN_0203e228 stat recalc + HP/PP refill */
        if (!pl) return 0u;
        int steps = (action == 2u) ? 5 : 1;
        g_dev_raw_exp_bypass = 1;
        for (int i = 0; i < steps; i++) {
            u8 *rec = prof + 44;
            if (rec[42] >= 100u) break;
            u32 cur = *(u32 *)rec;
            u32 req = *(u32 *)(rec + 4);
            u32 need = (req > cur) ? (req - cur) : 1u;
            FUN_0203e228(pl, need);
        }
        g_dev_raw_exp_bypass = 0;
        return (u32)prof[86];
    } else if (action == 3u) {
        /* +100,000 Meseta (clamped to 99,999,999) */
        s32 m = *(s32 *)(prof + 52) + 100000;
        if (m > 99999999) m = 99999999;
        *(s32 *)(prof + 52) = m;
        return (u32)m;
    } else if (action == 4u) {
        /* Refill HP & PP to max */
        if (!pl) return 0u;
        *(u16 *)(pl + 334) = *(u16 *)(prof + 56);
        *(u16 *)(pl + 336) = *(u16 *)(prof + 58);
        return 1u;
    }
    return 0u;
}

void FUN_020adb08(char *self) {
    u32 item[4];
    if (self == (char *)DAT_02108d04 && (g_dev_god_mode || g_dev_inf_pp)) {
        void *sm = FUN_02086e3c();
        u8 *prof = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
        if (prof) {
            if (g_dev_god_mode) *(u16 *)(self + 334) = *(u16 *)(prof + 56);
            if (g_dev_inf_pp)   *(u16 *)(self + 336) = *(u16 *)(prof + 58);
        }
    }
    if (psz_inline_shop_cam_active() || psz_inline_npc_active()) {
        g_dodge_pending = 0;
        return;
    }
    if ((*(u32 *)(self + 248) & 4096u) != 0u) {
        if (*(s16 *)(self + 3614) <= 0) {
            self[3613] = (char)FUN_02035b60(9u);
            *(s16 *)(self + 3614) = (s16)FUN_02035b60(15u);
        } else {
            (*(s16 *)(self + 3614))--;
        }
    } else {
        self[3613] = 0;
        *(s16 *)(self + 3614) = 0;
    }
    if (FUN_0203d27c(self) == 1) {
        if ((*(u32 *)(self + 248) & 2048u) == 0u)
            FUN_020add24(self);
        if (FUN_020ae168(self) || FUN_0203b41c(self)) {
            if (*(void **)(self + 660)) {
                FUN_020472bc(*(void **)(self + 660));
                *(void **)(self + 660) = (void *)0;
            }
            self[508] = 0;
            g_dodge_pending = 0;
            return;
        }
        if (*(u16 *)(self + 596) >= 6u && !FUN_02038774(self)) {
            self[508] = 0;
            if (!FUN_020bbfa8(1024u) && FUN_020bbfa8(512u) && !FUN_0203b6c4(self)) {
                item[0] = *(u32 *)(self + 384);
                item[1] = *(u32 *)(self + 388);
                item[2] = *(u32 *)(self + 392);
                item[3] = *(u32 *)(self + 396);
                if (*(u32 *)(self + 604) > 10u ||
                    (((u8 *)item)[1] == 10u && *(s32 *)(self + 576) != 3) ||
                    (((u8 *)item)[1] == 6u && *(s32 *)(self + 576) != 3)) {
                    if (FUN_0203d2a4(self) == 1) self[508] = 2;
                    else self[508] = 1;
                }
                (*(s32 *)(self + 604))++;
            } else {
                *(s32 *)(self + 604) = 0;
            }
            *(u16 *)(self + 656) = 0u;
            if (FUN_020bbf6c(512u) || !FUN_020bbfa8(512u))
                *(u16 *)(self + 318) = *(u16 *)(self + 194);
            *(u32 *)(self + 248) &= ~128u;
            if ((*(u32 *)(self + 248) & 16384u) == 0u)
                *(s32 *)(self + 212) = *(s32 *)(self + 216);
            if (((*(u16 *)((u8 *)DAT_02108c64 + 4) & 1024u) != 0u)) {
                if (FUN_0203b6c4(self) == 1) {
                    g_dodge_pending = 0;
                    FUN_020ad2c4(self);
                } else if (!psz_try_direct_dodge((u8 *)self)) {
                    FUN_020acdcc(self);
                }
            } else {
                g_dodge_pending = 0;
            }
            FUN_0203e038(self);
        } else {
            g_dodge_pending = 0;
            FUN_020ad660(self);
            if (*(void **)(self + 660)) FUN_02049138(*(void **)(self + 660), 0);
        }
    } else {
        /* #69 Live Menu Walk (PSO/PSU-style): allow analog stick locomotion while non-modal
         * gameplay menus are open (in both Dairon City AND Fields!), keeping D-Pad & face
         * buttons strictly on menu navigation! */
        if (self == (char *)DAT_02108d04 && psz_hud_allows_live_walk() &&
            ((*(u32 *)(self + 0x250)) & 8u) == 0u &&
            ((int (**)(void *))(*(void ***)self))[39](self) &&
            (((*(u16 *)((u8 *)DAT_02108c64 + 4) & 1024u) != 0u)) &&
            !FUN_0203b41c(self) && !FUN_020390f4(self) &&
            (g_analog_lx * g_analog_lx + g_analog_ly * g_analog_ly >= 26 * 26)) {
            *(u32 *)(self + 248) &= ~128u;
            if ((*(u32 *)(self + 248) & 16384u) == 0u)
                *(s32 *)(self + 212) = *(s32 *)(self + 216);
            FUN_020accb8(self, 0, 2);
            return;
        }
        ((void (**)(void *))(*(void ***)self))[50](self);
    }
}
