/*
 * visual_chat.c — Missing ARM9 Visual Chat / Pictochat callbacks & helpers
 *
 * Implements Ghidra-missed indirect button callbacks (from the 6 Visual Chat
 * button descriptor tables at 0x020fc084, 0x020f4d94, 0x020f4f48, 0x020f5010,
 * 0x020f4e80, 0x020fc218) plus the 4 auto-stubbed Visual Chat / bitmap-packer
 * routines (FUN_02080b7c, FUN_020a516c, FUN_020a6ff0, FUN_020a7360) and their
 * direct helpers (FUN_02080b6c, FUN_02080d5c, FUN_020a1198, FUN_020a11e0,
 * FUN_020a5b78, FUN_020a7118, FUN_020a77e0, FUN_020afebc).
 *
 * Without these registered in the WASM function table (via gen_data_c.py),
 * tapping Send / Clear / Log / Presets / Edit in Pictochat invokes raw DS
 * addresses like 0x020a5cb9 via call_indirect and traps with
 * RuntimeError: unreachable.
 */

#include <stdint.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t  s32;

/* Global state arrays in ARM9 data/BSS */
extern u8          DAT_0211a664[];
extern u8          DAT_0211a984[];
extern u8          DAT_0211a994[];
extern void       *DAT_02108d04;
extern signed char DAT_020fc1dc[];
extern const u8    DAT_020f2e5c[];

/* Existing ARM9 / shim functions */
extern int   FUN_0203ae60(void *mgr);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32 val, void *dst, u32 size);
extern void *FUN_02072af0(void);
extern void  FUN_02072c20(void *hud, int mode, int arg);
extern int   FUN_02073198(void);
extern void  FUN_02080d10(void *buf);
extern void  FUN_02080d20(void *dst, void *src);
extern void  FUN_02080d34(const void *src, void *dst);
extern int   FUN_02080d3c(void *dst, const void *src);
extern int   FUN_02080d78(void *unused, int bubble_style, void *data, int slot_idx);
extern void *FUN_02086e3c(void);
extern void *FUN_0208724c(void *mgr);
extern void *FUN_02096488(void);
extern int   FUN_020969a8(void *mgr, int idx);
extern void  FUN_020a1444(void *stat_ptr, int id);
extern void  FUN_020a5034(void);
extern void  FUN_020a5148(void *self, int request);
extern void  FUN_020a521c(void);
extern void *FUN_020a5240(void);
extern void *FUN_020a52d4(void);
extern void  FUN_020a53a8(void *self, int idx);
extern void  FUN_020a5cdc(void *self);
extern void  FUN_020a6e68(void *self);
extern void  FUN_020a7014(void *self);
extern void  FUN_020a737c(void *self);
extern void  FUN_020a73a0(void *self, int idx);
extern void  FUN_020a7478(void);
extern void  FUN_020a7490(void *self, void (*cb)(void));
extern void  FUN_020a75d0(void *canvas);
extern int   FUN_020a9830(void *log);
extern void *FUN_020a9834(void *log, int idx);
extern void  FUN_020a984c(void *log, int delta);
extern void *FUN_020aff4c(void *list, int idx);
extern void *FUN_020aff68(void *list, int row);
extern void  FUN_020aff8c(void *list, int delta);
extern void *FUN_020ba8a0(u32 size);
extern void  FUN_020ba8b4(void *p);
extern void  FUN_020c193c(int a, int sfx, int c, int d, int e);
extern int   FUN_020c2e14(int channel);

/* ── 1-bpp Pictochat bitmap packer & empty check ──────────────────────── */

/* 0x02080b7c: Pack 6144 bytes (0/1 pixels) -> 768 bytes (1-bpp MSB-first) */
int FUN_02080b7c(const u8 *src, u8 *dst) {
    int i, bit;
    for (i = 0; i < 768; i++) {
        u8 b = 0;
        for (bit = 0; bit < 8; bit++) {
            if (*src == 1) {
                b |= DAT_020f2e5c[bit];
            }
            src++;
        }
        *dst++ = b;
    }
    return 0;
}

/* 0x02080b6c: Thunk -> FUN_02080b7c */
int FUN_02080b6c(const u8 *src, u8 *dst) {
    return FUN_02080b7c(src, dst);
}

/* 0x02080d5c: Return 1 if 768-byte packed 1-bpp bitmap is all zeros, else 0 */
int FUN_02080d5c(const void *buf) {
    const u32 *w = (const u32 *)buf;
    int i;
    for (i = 0; i < 192; i++) {
        if (w[i] != 0) return 0;
    }
    return 1;
}

/* ── Visual Chat play-record counters ─────────────────────────────────── */

/* 0x020a1198: Increment Visual Chat sent counter (id=1) */
void FUN_020a1198(void) {
    u8 *p = (u8 *)FUN_0208724c(FUN_02086e3c());
    if (p) FUN_020a1444(p + 0x644 + 0xec, 1);
}

/* 0x020a11e0: Increment Shortcut Chat sent counter (id=2) */
void FUN_020a11e0(void) {
    u8 *p = (u8 *)FUN_0208724c(FUN_02086e3c());
    if (p) FUN_020a1444(p + 0x644 + 0xec, 2);
}

/* ── HUD[2] Visual Chat state machine Update (0x020a516c) ─────────────── */

void FUN_020a516c(void) {
    u32 *g = (u32 *)DAT_0211a664;
    u32 state = g[6];
    if (state == 1u) {
        if (!FUN_020c2e14(2)) return;
        u8 *panel = (u8 *)(unsigned long)g[5];
        if (panel) {
            *(u32 *)(panel + 0x3c) = 2u;
            void (**vt)(void *) = *(void (***)(void *))panel;
            if (vt && vt[2]) vt[2](panel);
        }
        g[6] = 2u;
    } else if (state == 2u) {
        if (g[5] != 0u) return;
        /* Clear Sub-BG1 tilemap when switching between Visual Chat Draw / Log / Presets */
        FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
        FUN_020a5034();
        g[6] = 0u;
    } else if (state == 3u) {
        if (!FUN_020c2e14(2)) return;
        u8 *panel = (u8 *)(unsigned long)g[5];
        if (panel) {
            void (**vt)(void *) = *(void (***)(void *))panel;
            if (vt && vt[2]) vt[2](panel);
            return;
        }
        if (g[2] != 0u) {
            g[2] = 0u;
            void (*cb)(void) = (void (*)(void))(unsigned long)g[1];
            if (cb) {
                cb();
                g[1] = 0u;
            }
            g[6] = 0u;
            return;
        }
        int next_hud = 0;
        if (DAT_02108d04 && FUN_0203ae60(DAT_02108d04)) {
            next_hud = 7;
        }
        FUN_02072c20(FUN_02072af0(), next_hud, 0);
        g[6] = 0u;
    }
}

/* ── Drawing Canvas empty check & Send / Clear / Switch callbacks ─────── */

/* 0x020a77e0: Return 1 if 6144-byte canvas mask at (canvas + 4) is empty */
int FUN_020a77e0(const void *canvas) {
    const u32 *w = (const u32 *)((const u8 *)canvas + 4);
    u32 i;
    for (i = 0; i < 0x600u; i++) {
        if (w[i] != 0) return 0;
    }
    return 1;
}

/* 0x020a5b78: Send drawn Pictochat message */
void FUN_020a5b78(u8 *s, int sender_id) {
    if (*(s32 *)(s + 0xd0) > 0) {
        FUN_020c193c(0, 5, 0, 0, -1);
        return;
    }
    if (FUN_020a77e0(s + 0xf4) != 0) {
        FUN_020c193c(0, 5, 0, 0, -1);
        return;
    }
    int style = 0;
    if ((*(u16 *)(s + 0x62) & 4u) != 0) {
        style = 1;
    } else if ((*(u16 *)(s + 0x64) & 4u) != 0) {
        style = 2;
    }
    int sent = 0;
    void *buf = FUN_020ba8a0(768u);
    if (buf) {
        FUN_02080b6c(s + 0xf8, (u8 *)buf);
        sent = FUN_02080d78((void *)(unsigned long)sender_id, style, buf, 0);
        FUN_020ba8b4(buf);
    }
    if (!sent) {
        FUN_020c193c(0, 5, 0, 0, -1);
        return;
    }
    FUN_02080d3c(s + 0x1914, s + 0xf8);
    FUN_020a75d0(s + 0xf4);
    FUN_020a5cdc(s);
    *(s32 *)(s + 0xd0) = 60;
    FUN_020a1198();
}

/* 0x020a5cb8: Button [1] SEND callback (0x020fc084) */
void FUN_020a5cb8(void) {
    u8 *s = *(u8 **)(DAT_0211a984 + 4);
    if (s) {
        int id = FUN_02073198();
        if (id < 0) id = 0;
        FUN_020a5b78(s, id);
    }
}

/* 0x020a5c74: Clear canvas (or restore undo backup if already empty) */
static void visual_chat_clear_undo(u8 *s) {
    if (FUN_020a77e0(s + 0xf4) == 0) {
        FUN_02080d3c(s + 0x1914, s + 0xf8);
        FUN_020a75d0(s + 0xf4);
    } else {
        FUN_02080d34(s + 0x1914, s + 0xf8);
        FUN_02080d10(s + 0x1914);
    }
    FUN_020a5cdc(s);
}

/* 0x020a5c60: Button [5] CLEAR/UNDO callback (0x020fc084, 0x020f4d94) */
void FUN_020a5c60(void) {
    u8 *s = *(u8 **)(DAT_0211a984 + 4);
    if (s) visual_chat_clear_undo(s);
}

/* 0x020a5f2c: Button [9] switch to Chat Log (0x020fc084) */
void FUN_020a5f2c(void) {
    u8 *s = *(u8 **)(DAT_0211a984 + 4);
    if (s) FUN_020a5148(s, 1);
}

/* 0x020a5f44: Button [1] SAVE edited preset callback (0x020f4d94) */
void FUN_020a5f44(void) {
    u8 *s = *(u8 **)(DAT_0211a984 + 4);
    if (s) {
        *(u32 *)(DAT_0211a984 + 12) = 1u;
        FUN_020a5148(s, (*(u32 *)(s + 0x1c18) == 1u) ? 2 : 6);
    }
}

/* ── Chat Log & Preset List Callbacks (0x020a6c70..0x020a7368) ────────── */

/* 0x020a7118: Send a saved/log 1-bpp Pictochat entry */
int FUN_020a7118(u8 *s, u8 *entry, int slot_idx) {
    if (*(s32 *)(s + 0xd0) == 0 && FUN_02080d5c(entry) == 0) {
        int id = FUN_02073198();
        if (id < 0) id = 0;
        FUN_02080d78((void *)(unsigned long)id, (int)entry[768], entry, slot_idx);
        *(s32 *)(s + 0xd0) = 60;
        return 1;
    }
    FUN_020c193c(0, 5, 0, 0, -1);
    return 0;
}

/* 0x020a6c70: Back button in Chat Log (0x020f4f48 [3]) */
void FUN_020a6c70(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    if ((*(u16 *)(s + 0x56) & 4u) != 0) {
        FUN_020a53a8(s, 1);
        *(u32 *)(s + 0x13c) = 0u;
        *(u32 *)(s + 0xf0) = 1u;
        FUN_020a73a0(s, -1);
    } else {
        FUN_020a5148(s, 0);
    }
}

/* 0x020a6cc8: Scroll Chat Log down (0x020f4f48 [4]) */
void FUN_020a6cc8(void) {
    if (*(void **)(DAT_0211a994 + 4)) {
        void *log = FUN_020a5240();
        if (log) FUN_020a984c(log, 1);
    }
}

/* 0x020a6ce8: Scroll Chat Log up (0x020f4f48 [5]) */
void FUN_020a6ce8(void) {
    if (*(void **)(DAT_0211a994 + 4)) {
        void *log = FUN_020a5240();
        if (log) FUN_020a984c(log, -1);
    }
}

/* 0x020a6d08: Enter "Save Log Entry" mode (0x020f4f48 [1]) */
void FUN_020a6d08(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    if (*(u32 *)(s + 0x13c) == 0u) {
        *(u32 *)(s + 0x13c) = 1u;
        FUN_020a73a0(s, 0);
        *(u32 *)(s + 0xf0) = 0u;
    }
}

/* 0x020a6d3c: Back from Pick-Slot-to-Save (0x020f5010 [3]) */
void FUN_020a6d3c(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (s) FUN_020a5148(s, 1);
}

/* 0x020a6da8: Save-complete callback -> return to Chat Log */
void FUN_020a6da8(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (s) FUN_020a5148(s, 1);
}

/* 0x020a6d54: Tap target preset slot to save copied Log entry (0x020f5010 [7..9]) */
void FUN_020a6d54(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    void *src = FUN_020a52d4();
    u8 *list = *(u8 **)(s + 0xfc);
    int row = *(s32 *)(s + 0xd4) - 7;
    void *dst = FUN_020aff68(list, row);
    FUN_02080d20(dst, src);
    *(u32 *)(list + 16) = 1u;
    *(u32 *)(s + 0x44) = 0u;
    FUN_020a7490(s, FUN_020a6da8);
}

/* 0x020a6dc0: Scroll Presets up (0x020f5010 / 0x020f4e80 / 0x020fc218 [4]) */
void FUN_020a6dc0(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (s) FUN_020aff8c(*(void **)(s + 0xfc), -1);
}

/* 0x020a6ddc: Scroll Presets down (0x020f5010 / 0x020f4e80 / 0x020fc218 [5]) */
void FUN_020a6ddc(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (s) FUN_020aff8c(*(void **)(s + 0xfc), 1);
}

/* 0x020a6df8: Tap Chat Log row (0x020f4f48 [7..9]) */
void FUN_020a6df8(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    int row = *(s32 *)(s + 0xd4) - 7;
    void *log = FUN_020a5240();
    if (FUN_020a9830(log) > row) {
        if (*(u32 *)(s + 0x13c) == 1u) {
            FUN_020a6e68(s);
        } else {
            u8 *entry = (u8 *)FUN_020a9834(log, row);
            if (entry && FUN_020a7118(s, entry, 0)) {
                FUN_020a1198();
            }
        }
    } else {
        FUN_020c193c(0, 5, 0, 0, -1);
    }
}

/* 0x020a6eb0: Tap Preset / Shortcut row (0x020f4e80 / 0x020fc218 [7..9]) */
void FUN_020a6eb0(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    if (*(u32 *)(s + 0xec) != 0u) return;
    u32 state = *(u32 *)(s + 0x13c);
    if (state == 1u) {
        FUN_020a7014(s);
        return;
    }
    if (state == 2u) {
        u8 *list = *(u8 **)(s + 0xfc);
        int dst_idx = (*(s32 *)(s + 0xd4) - 7) + *(s32 *)(list + 8);
        int src_idx = (int)DAT_020fc1dc[1];
        if (src_idx != dst_idx) {
            void *src_p = FUN_020aff4c(list, src_idx);
            void *dst_p = FUN_020aff4c(list, dst_idx);
            FUN_02080d20(dst_p, src_p);
            *(u32 *)(list + 16) = 1u;
            FUN_020a7490(s, FUN_020a7478);
            *(u32 *)(s + 0x13c) = 0u;
            FUN_020a53a8(s, 1);
            FUN_020c193c(0, 17, 0, 0, -1);
        } else {
            FUN_020c193c(0, 5, 0, 0, -1);
        }
        *(u32 *)(s + 0xf0) = 1u;
        return;
    }
    u8 *list = *(u8 **)(s + 0xfc);
    if (!list) return;
    int row = *(s32 *)(s + 0xd4) - 7;
    u8 *entry = (u8 *)FUN_020aff68(list, row);
    int idx = row + *(s32 *)(list + 8);
    int sent = FUN_020a7118(s, entry, idx);
    u32 mode = *(u32 *)(s + 0xf4);
    if (mode == 0u && sent) {
        u8 *log = (u8 *)FUN_020a5240();
        *(u32 *)(log + 24) = 0u;
        *(u32 *)(log + 28) = 1u;
    }
    if (mode == 2u && sent) {
        FUN_020a1198();
    }
    if (mode == 3u) {
        if (FUN_020969a8(FUN_02096488(), idx)) {
            FUN_020a11e0();
        }
    }
}

/* 0x020a6ff0: Save-complete callback -> open editor (4 or 7) */
void FUN_020a6ff0(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (s) {
        FUN_020a5148(s, (*(u32 *)(s + 0xf4) == 2u) ? 4 : 7);
    }
}

/* 0x020a7250: Edit mode button (0x020fc218 [0]) */
void FUN_020a7250(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    *(u32 *)(s + 0x13c) = 1u;
    *(u32 *)(s + 0x148) = 0u;
    *(u32 *)(s + 0xf0) = 0u;
    FUN_020a73a0(s, 2);
}

/* 0x020a7284: Copy mode button (0x020fc218 [1]) */
void FUN_020a7284(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    *(u32 *)(s + 0x13c) = 1u;
    *(u32 *)(s + 0x148) = 1u;
    FUN_020a73a0(s, 0);
    *(u32 *)(s + 0xf0) = 0u;
}

/* 0x020a72b8: Delete mode button (0x020fc218 [2]) */
void FUN_020a72b8(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    *(u32 *)(s + 0x13c) = 1u;
    *(u32 *)(s + 0x148) = 2u;
    FUN_020a73a0(s, (*(u32 *)(s + 0xf4) == 3u) ? 8 : 3);
    *(u32 *)(s + 0xf0) = 0u;
}

/* 0x020a72fc: Cancel / Back button (0x020f4e80 / 0x020fc218 [3]) */
void FUN_020a72fc(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (!s) return;
    if (*(u32 *)(s + 0x13c) != 0u) {
        FUN_020a53a8(s, 0);
        FUN_020a53a8(s, 1);
        FUN_020a53a8(s, 2);
        *(u32 *)(s + 0x13c) = 0u;
        FUN_020a73a0(s, -1);
        *(u32 *)(s + 0xf0) = 1u;
    } else {
        FUN_020a737c(s);
    }
}

/* 0x020a7360: Save-complete callback -> close Visual Chat */
void FUN_020a7360(void) {
    FUN_020a521c();
}

/* 0x020a7368: Close button (0x020f4e80 / 0x020fc218 [6]) */
void FUN_020a7368(void) {
    u8 *s = *(u8 **)(DAT_0211a994 + 4);
    if (s) FUN_020a737c(s);
}

/* 0x020afebc: Empty helper (bx lr) */
void FUN_020afebc(void) {
}
