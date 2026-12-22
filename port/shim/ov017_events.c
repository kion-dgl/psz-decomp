/* Native macOS port implementations for GameState 12: ov017 (Visual Novel Story Events).
 * Provides the remaining Ghidra-missed / unbanked functions in ov017.bin alongside the
 * 198 already-banked functions in src/ov017/*.c so all story cutscenes and Dairon City
 * NPC conversations play out natively.
 */
#include "port_host_api.h"
#include "../host_mac/psz_frontend_state.h"

/* ---- External ARM9 functions ---- */
extern u32   FUN_02001540(void *, int, u32);
extern int   FUN_020038ec(char *, u32, const char *, ...);
extern char *FUN_02003d54(char *, const char *, u32);
extern s8   *FUN_02003dd4(s8 *, const s8 *, u32);
extern int   FUN_02003e24(const char *, const char *);
extern u8   *FUN_0200c938(u8 *, int);
extern void *FUN_0200d16c(void);
extern int   FUN_0200d3a4(void *, int, int);
extern u32   FUN_02035b60(u32);
extern void  FUN_0205dae0(int);
extern void  FUN_0205dbf8(u16);
extern u32   FUN_0205df50(void);
extern u32   FUN_0205dfc8(void);
extern void *FUN_0205e070(void);
extern void  FUN_0206557c(u32, void *, s32);
extern int   FUN_02078620(void *, int);
extern int   FUN_02079338(void);
extern int   FUN_0207937c(void);
extern int   FUN_02079394(void);
extern int   FUN_020793ac(void);
extern int   FUN_02084bf8(void *);
extern int   FUN_02084c0c(void *);
extern u32   FUN_02084cc0(void *);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern u32   FUN_020872c4(void *);
extern int   FUN_0208ef48(void *, const void *, u32);
extern void  FUN_0208efd4(void *, int);
extern void *FUN_0208f068(void);
extern void  FUN_02090ba8(void);
extern void  FUN_02090bd4(void);
extern void *FUN_020ba0bc(void);
extern s32   FUN_020ba288(const char *);
extern int   FUN_020ba2d4(const char *, char *);
extern void *FUN_020ba374(const char *, int *, int);
extern void *FUN_020ba440(void *);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern void *FUN_020ba8bc(u32, int);
extern void  FUN_020ba8c4(void *);
extern int   FUN_020bbf6c(u32);
extern int   FUN_020bbf94(u32);
extern int   FUN_020bbfa8(u32);
extern int   FUN_020c1814(void);
extern void  FUN_020c183c(int);
extern void  FUN_020c189c(int, int);
extern void  FUN_020c18d8(u32, int);
extern void  FUN_020c193c(u32, u32, int, u32, int);
extern void  FUN_020c1988(int);
extern void  FUN_020c1a78(int, int);
extern void  FUN_020c1aac(u32, int);
extern void  FUN_020c1d7c(int, int, int, u32, int);
extern void  FUN_020c2d94(int, int, int);
extern void  FUN_02017d14(void *, u32, int, int, int);
extern void *FUN_020c39b4(void *);
extern void *FUN_020c3a1c(void);
extern int   FUN_02077664(void *);
extern int   FUN_02033430(void *, int, int, int);
extern void  FUN_020a1218(int);
extern int   psz_inline_shop_cam_active(void);
extern void *FUN_020c1fc8(void);
extern void  FUN_020c20ec(void *);
extern int   FUN_020c2438(void *, u32, u32, u32);
extern void  FUN_020c2624(void *, int *);
extern void *FUN_020c2b50(void *);
extern void *FUN_020c2b68(void *);
extern void  FUN_020c2b84(void *, u32, u32, u32, u32);
extern void  FUN_020c324c(void *, int);
extern void *FUN_020c3564(void *);
extern void  FUN_020c3578(void *);
extern void  FUN_020c35ac(void *, int);
extern void  FUN_020c35d4(void *, const void *);
extern void  FUN_020c3788(void *, const void *, int, int, u32);
extern void  FUN_020c38f0(void *, u32);
extern u32   FUN_020c3f00(void *, const void *, u32);
extern u32   FUN_020c3f6c(const void *, u32);
extern void *memcpy(void *, const void *, unsigned long);

/* ---- External ARM9 data ---- */
extern u32   DAT_020fcb24[];
extern int   UNK_020f2880[];
extern void *DAT_02108c64;
extern void *DAT_02108c68;
extern void *DAT_02108c74[];
extern u8    DAT_0211a3c4[];
extern u8    DAT_0211a51c[];
extern u64   DAT_0211c844[];

/* Live in-engine town NPC dialog state (runs ov017 VM + msg/choice inside live 60 FPS ov004) */
static int g_ov017_inline_mode = 0;
static int g_ov017_inline_cooldown = 0;
static int g_ov017_inline_eat_first = 0;
static s32 g_ov017_inline_npc_pos[3] = { 0, 0, 0 };
static u8  g_ov017_inline_scratch[16384];

/* ---- External ov017 banked functions (src/ov017/*.c) ---- */
extern void  FUN_overlay_17__0211e640(void);
extern s32   FUN_overlay_17__0211e6a8(u32, u32, const void *, const void *, const void *, u32);
extern void  FUN_overlay_17__0211e784(u32);
extern void *FUN_overlay_17__0211e7a8(u32);
extern void  FUN_overlay_17__0211e8dc(void *, int);
extern void  FUN_overlay_17__0211e928(void *, int, int);
extern void  FUN_overlay_17__0211e95c(void *, int, int, int);
extern void  FUN_overlay_17__0211e984(void *, int, int, int, int);
extern void  FUN_overlay_17__0211e998(void *, int, int, u32);
extern void  FUN_overlay_17__0211fbb0(void *);
extern void  FUN_overlay_17__0211fc64(void *);
extern void  FUN_overlay_17__0211fd40(void *, int);
extern void  FUN_overlay_17__0211fdfc(void *);
extern void  FUN_overlay_17__0211fe18(void *, int);
extern void  FUN_overlay_17__0211ff70(void *);
extern void  FUN_overlay_17__021204a8(void *, int, int);
extern void *FUN_overlay_17__02120980(void);
extern void  FUN_overlay_17__02120d6c(void *, int);
extern int   FUN_overlay_17__02120e50(void *, int, u32, u32, u32);
extern void  FUN_overlay_17__02120e78(void *, int, u32);
extern void *FUN_overlay_17__0212128c(void *);
extern void  FUN_overlay_17__0212136c(void *);
extern void  FUN_overlay_17__021213c0(void *);
extern void  FUN_overlay_17__021213d4(void *, int);
extern void  FUN_overlay_17__0212150c(void *, int);
extern void  FUN_overlay_17__02121ca4(void *, int, u32);
extern void  FUN_overlay_17__02121cd8(void *, int);
extern void  FUN_overlay_17__02121f00(void *, const void *);
extern s8   *FUN_overlay_17__0212239c(void *, int);
extern void *FUN_overlay_17__021223cc(void *, int);
extern int   FUN_overlay_17__021223f4(void *, void *, u32, void **, int);
extern int   FUN_overlay_17__02122754(int);
extern void  FUN_overlay_17__02122770(void *, int, const char *);
extern int   FUN_overlay_17__02122828(void *);
extern void  FUN_overlay_17__02122c0c(void *, const void *);
extern int   FUN_overlay_17__02123788(void *, const void *);
extern void *FUN_overlay_17__02123bd8(void *);
extern void *FUN_overlay_17__02123c18(void *);
extern int   FUN_overlay_17__02123d30(void *);
extern void  FUN_overlay_17__02123d58(void *, int);
extern void  FUN_overlay_17__02123d6c(void *, int);
extern void  FUN_overlay_17__02123df4(void *, int);
extern int   FUN_overlay_17__02123eec(void *);
extern int   FUN_overlay_17__02124254(void *, const void *);

/* ---- External ov017 rodata / bss tables ---- */
extern u8    DAT_overlay_17__02124ee4[];
extern u8    DAT_overlay_17__02124f04[];
extern u8    DAT_overlay_17__02124f24[];
extern u8    DAT_overlay_17__02124f44[];
extern u32   DAT_overlay_17__021250a0[];
extern u32   DAT_overlay_17__021251f8[];
extern u32   DAT_overlay_17__021253dc[];
extern u8    DAT_overlay_17__02125d10[];
extern u8    DAT_overlay_17__02125d24[];
extern u32   DAT_overlay_17__02125d30[];
extern u32   DAT_overlay_17__02125ff8[];
extern const char DAT_overlay_17__021268dc[];
extern const char DAT_overlay_17__021268e4[];
extern const char DAT_overlay_17__02126900[];
extern const char DAT_overlay_17__02126904[];
extern const char DAT_overlay_17__02126920[];
extern const char DAT_overlay_17__02126924[];
extern const char DAT_overlay_17__0212692c[];
extern const char DAT_overlay_17__02126930[];
extern const char DAT_overlay_17__02126938[];
extern const char DAT_overlay_17__02126940[];
extern const char DAT_overlay_17__02126948[];
extern const char DAT_overlay_17__02126950[];
extern const char DAT_overlay_17__02126958[];
extern const char DAT_overlay_17__0212695c[];
extern const char DAT_overlay_17__02126960[];
extern const char DAT_overlay_17__02126964[];
extern const char DAT_overlay_17__02126968[];
extern const char DAT_overlay_17__0212696c[];
extern const char DAT_overlay_17__02126970[];
extern const char DAT_overlay_17__02126974[];
extern const char DAT_overlay_17__0212697c[];
extern const char DAT_overlay_17__02126984[];
extern const char DAT_overlay_17__02126988[];
extern const char DAT_overlay_17__02126990[];
extern const char DAT_overlay_17__02126998[];
extern const char DAT_overlay_17__0212699c[];
extern u8    DAT_overlay_17__021269ac[];
extern u8    DAT_overlay_17__02126ab0[];
extern u32   DAT_overlay_17__02126ac0[];
extern void *DAT_overlay_17__02126ac8[];

/* ---- Forward declarations of ov017 functions defined in this file ---- */
void  FUN_overlay_17__0211ff8c(u8 *self);
void  FUN_overlay_17__02120004(u8 *self);
void  FUN_overlay_17__02120060(u8 *self);
void  FUN_overlay_17__02120660(u8 *self, int idx, int blink_en, int talk_en, int dim);
void  FUN_overlay_17__02120780(u8 *self, int idx);
void  FUN_overlay_17__02120874(u8 *self, int idx);
int   FUN_overlay_17__02120964(u8 *self, int idx);
int   FUN_overlay_17__02120c68(u8 *self);
int   FUN_overlay_17__02120c7c(u8 *self);
int   FUN_overlay_17__02120c90(u8 *self, s32 *out_x, s32 *out_y);
void  FUN_overlay_17__02120cd4(u8 *self);
void  FUN_overlay_17__02120d08(u8 *self);
void  FUN_overlay_17__02120db8(u8 *self);
void  FUN_overlay_17__021212b0(u8 *self);
void  FUN_overlay_17__02121304(u8 *self);
void  FUN_overlay_17__02121358(u8 *self);
void  FUN_overlay_17__021214c0(u8 *self);
void  FUN_overlay_17__02121564(u8 *self);
void  FUN_overlay_17__0212193c(u8 *self);
void  FUN_overlay_17__02121a38(u8 *self, const char *p1, const char *p2, u32 flags);
void  FUN_overlay_17__02121a70(u8 *self);
int   FUN_overlay_17__02121c78(u8 *self);
int   FUN_overlay_17__02121c90(u8 *self);
void  FUN_overlay_17__02121d90(u8 *self);
void  FUN_overlay_17__02121fc4(u8 *self);
void  FUN_overlay_17__021221f4(u8 *self);
void  FUN_overlay_17__021237ec(u8 *self, const void *script);
void  FUN_overlay_17__021238c0(u8 *self, const char *name, s8 kind, s32 val);
void  FUN_overlay_17__021238dc(u8 *self);
void *FUN_overlay_17__02123b10(u8 *self, const char *path, int invert);
void *FUN_overlay_17__02123b54(u8 *self);
void  FUN_overlay_17__02123c60(u8 *self);
int   FUN_overlay_17__02123c9c(u8 *self, const char *path, int invert, int run_async);
int   FUN_overlay_17__02123ce0(u8 *self, const void *script, int run_async);
void  FUN_overlay_17__02123d94(u8 *self, s32 fast);
void *FUN_overlay_17__02123ff8(u8 *self);
void  FUN_overlay_17__021240d8(u8 *self);
void *FUN_overlay_17__021240fc(u8 *self);
void  FUN_overlay_17__02124130(u8 *self);
u8   *FUN_overlay_17__02124144(u8 *table, const char *key);

/* ============================================================================
 * Sprite / Resource Pool Teardown & No-ops
 * ============================================================================ */
void FUN_overlay_17__0211e658(void) {
    int i;
    for (i = 0; i < 32; i++) {
        void *obj = DAT_overlay_17__02126ac8[i];
        if (obj) {
            void (**vt)(void *) = *(void (***)(void *))obj;
            if (vt && vt[1]) vt[1](obj);
            DAT_overlay_17__02126ac8[i] = (void *)0;
        }
    }
    DAT_overlay_17__02126ac0[1] = 0u;
    if (DAT_overlay_17__02126ac0[0]) {
        FUN_020ba8ac((void *)(unsigned long)DAT_overlay_17__02126ac0[0]);
        DAT_overlay_17__02126ac0[0] = 0u;
    }
}

void FUN_overlay_17__0211fb4c(void) {}
void FUN_overlay_17__02120b70(void) {}
void FUN_overlay_17__02120cd0(void) {}
void FUN_overlay_17__0212411c(void) {}
void FUN_overlay_17__02124aa4(void) {}
void FUN_overlay_17__02124aa8(void) {}
void FUN_overlay_17__02124aac(void) {}
void FUN_overlay_17__02124ab0(void) {}
void FUN_overlay_17__02124ab4(void) {}
void FUN_overlay_17__02124b80(void) {}

/* ============================================================================
 * Background / Event Picture Manager (0x0211fc80..0x021200b4)
 * ============================================================================ */
void *FUN_overlay_17__0211fc80(u8 *self) {
    *(s32 *)(self + 0) = -1;
    *(s32 *)(self + 4) = 0;
    *(s32 *)(self + 8) = 0;
    *(s32 *)(self + 12) = 55;
    *(s32 *)(self + 16) = 0;
    *(s32 *)(self + 20) = 0;
    *(s32 *)(self + 24) = 0;
    *(s32 *)(self + 28) = 0;
    *(s32 *)(self + 32) = 0;
    *(s32 *)(self + 36) = 0;
    return self;
}

void *FUN_overlay_17__0211fca0(u8 *self) {
    s32 h = *(s32 *)(self + 0);
    if (h != -1) {
        FUN_overlay_17__0211e784((u32)h);
        *(s32 *)(self + 0) = -1;
    }
    return self;
}

void FUN_overlay_17__0211fcbc(u8 *self) {
    s32 h = *(s32 *)(self + 0);
    if (h == -1) return;
    void *obj = FUN_overlay_17__0211e7a8((u32)h);
    if (!obj) return;
    FUN_overlay_17__0211ff8c(self);
    FUN_overlay_17__02120004(self);
    FUN_overlay_17__02120060(self);
    FUN_overlay_17__0211fbb0(obj);
    FUN_overlay_17__0211fc64(obj);
    if (*(s32 *)(self + 4) == 255 && *(s32 *)(self + 8) == 1 && *(s32 *)(self + 12) != 55) {
        if (*(s32 *)(self + 16) == 0) {
            FUN_overlay_17__0211fdfc(self);
            FUN_overlay_17__0211fd40(self, *(s32 *)(self + 12));
        } else {
            FUN_overlay_17__0211ff70(self);
            FUN_overlay_17__0211fe18(self, *(s32 *)(self + 12));
        }
        *(s32 *)(self + 4) = 255;
        *(s32 *)(self + 8) = 0;
        *(s32 *)(self + 12) = 55;
        *(s32 *)(self + 20) = 0;
        *(s32 *)(self + 24) = 0;
        *(s32 *)(self + 28) = 0;
        *(s32 *)(self + 32) = 0;
        *(s32 *)(self + 36) = 0;
    }
}

void FUN_overlay_17__0211ff8c(u8 *self) {
    void *obj = FUN_overlay_17__0211e7a8(*(u32 *)(self + 0));
    if (!obj) return;
    FUN_overlay_17__02120980();
    if (*(s32 *)(self + 20) == 0) {
        s32 step = *(s32 *)(self + 36);
        s32 lim = *(s32 *)(self + 32);
        s32 v = *(s32 *)(self + 24) + step;
        if (step < 0) {
            if (v <= lim) v = lim;
        } else {
            if (v >= lim) v = lim;
        }
        *(s32 *)(self + 24) = v;
    } else {
        s32 step = *(s32 *)(self + 36);
        s32 lim = *(s32 *)(self + 32);
        s32 v = *(s32 *)(self + 28) + step;
        if (step < 0) {
            if (v <= lim) v = lim;
        } else {
            if (v >= lim) v = lim;
        }
        *(s32 *)(self + 28) = v;
    }
    FUN_overlay_17__0211e984(obj, 0, 0, *(s32 *)(self + 24), *(s32 *)(self + 28));
}

void FUN_overlay_17__02120004(u8 *self) {
    void *obj = FUN_overlay_17__0211e7a8(*(u32 *)(self + 0));
    if (!obj) return;
    FUN_overlay_17__02120980();
    s32 a = *(s32 *)(self + 4);
    if (*(s32 *)(self + 8) == 1) {
        a += 40;
        if (a > 255) a = 255;
    } else {
        a -= 40;
        if (a < 0) a = 0;
    }
    *(s32 *)(self + 4) = a;
    FUN_overlay_17__0211e998(obj, 2, 0, ((u32)a) << 24);
    FUN_overlay_17__0211e95c(obj, 2, 0, (a == 0) ? 1 : 0);
}

void FUN_overlay_17__02120060(u8 *self) {
    void *obj = FUN_overlay_17__0211e7a8(*(u32 *)(self + 0));
    if (!obj) return;
    s32 qx = 0, qy = 0;
    int active = FUN_overlay_17__02120c90((u8 *)FUN_overlay_17__02120980(), &qx, &qy);
    FUN_overlay_17__0211e984(obj, 1, 0, qx + *(s32 *)(self + 24), qy + *(s32 *)(self + 28));
    FUN_overlay_17__0211e95c(obj, 1, 0, (active == 0) ? 1 : 0);
}

void FUN_overlay_17__021200b4(u32 mask) {
    volatile u32 *dispcnt = (volatile u32 *)0x04000000u;
    u32 layers = (*dispcnt >> 8) & 0x1fu;
    layers &= ~mask;
    *dispcnt = (*dispcnt & 0xffffe0ffu) | ((layers & 0x1fu) << 8);
}

/* ============================================================================
 * Sub-screen Event BG + Sprite Controller (0x021200dc..0x021201b0)
 * ============================================================================ */
void *FUN_overlay_17__021200dc(u8 *self, u32 bg_path, u32 obj_path) {
    *(void **)(self + 0) = (void *)0;
    *(s32 *)(self + 4) = -1;
    void *bg = FUN_020ba894(4);
    if (bg) bg = FUN_020c2b50(bg);
    *(void **)(self + 0) = bg;
    if (bg) FUN_020c2b84(bg, bg_path, 7, 1, 1);
    *(s32 *)(self + 4) = FUN_020c2438(FUN_020c1fc8(), obj_path, obj_path, 2);
    DAT_020fcb24[0] = 1u;
    FUN_overlay_17__021200b4(16u);
    return self;
}

void *FUN_overlay_17__02120134(u8 *self) {
    void *bg = *(void **)(self + 0);
    if (bg) {
        FUN_020c2b68(bg);
        FUN_020ba8ac(bg);
        *(void **)(self + 0) = (void *)0;
    }
    FUN_020c2624(FUN_020c1fc8(), (int *)(self + 4));
    FUN_020c20ec(FUN_020c1fc8());
    return self;
}

void FUN_overlay_17__02120168(u8 *self) {
    if (FUN_02084bf8(DAT_0211a51c) == 1) {
        u8 item[16];
        u16 idx = (FUN_02084c0c(DAT_0211a51c) == 1) ? 0u : 4u;
        *(u16 *)(item + 0) = idx;
        *(u16 *)(item + 2) = 0;
        *(u16 *)(item + 4) = 0;
        *(u16 *)(item + 6) = 0;
        *(u32 *)(item + 8) = 0x1000u;
        *(u32 *)(item + 12) = 0x0016f000u;
        FUN_020c324c(item, *(s32 *)(self + 4));
    }
}

/* ============================================================================
 * Character Portrait Manager (0x021201b4..0x0212097e)
 * ============================================================================ */
void *FUN_overlay_17__021201b4(u8 *self) {
    int i;
    *(u32 *)(self + 0) = 0u;
    FUN_02001540(self + 4, 0, 0x528u);
    for (i = 0; i < 2; i++) {
        *(s32 *)(self + 0x52c + i * 4) = -1;
    }
    return self;
}

void *FUN_overlay_17__021201e4(u8 *self) {
    int i;
    for (i = 0; i < 33; i++) {
        u8 *slot = self + i * 40;
        s32 h0 = *(s32 *)(slot + 8);
        if (h0 != -1) FUN_overlay_17__0211e784((u32)h0);
        *(s32 *)(slot + 8) = -1;
        s32 h1 = *(s32 *)(slot + 12);
        if (h1 != -1) FUN_overlay_17__0211e784((u32)h1);
        *(s32 *)(slot + 12) = -1;
    }
    return self;
}

void FUN_overlay_17__0212021c(u8 *self) {
    int talking_id = FUN_overlay_17__02120c68((u8 *)FUN_overlay_17__02120980());
    int speaker_id = FUN_overlay_17__02120c7c((u8 *)FUN_overlay_17__02120980());
    int i;
    for (i = 0; i < 33; i++) {
        u8 *slot = self + i * 40;
        if (*(s32 *)(slot + 4) == 0) continue;
        int fading = (*(s32 *)(slot + 32) != 255) ? 1 : 0;
        int blink_en = fading ? 0 : 1;
        int talk_en = (talking_id == i && !fading) ? 1 : 0;
        int dim = (speaker_id > 0 && speaker_id != i) ? 1 : 0;
        FUN_overlay_17__02120660(self, i, blink_en, talk_en, dim);
        FUN_overlay_17__02120780(self, i);
        FUN_overlay_17__02120874(self, i);
        void *o0 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 8));
        if (o0) {
            FUN_overlay_17__0211fbb0(o0);
            FUN_overlay_17__0211fc64(o0);
        }
        void *o1 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 12));
        if (o1) {
            FUN_overlay_17__0211fbb0(o1);
            FUN_overlay_17__0211fc64(o1);
        }
        if (FUN_overlay_17__02120964(self, i) == 0) {
            FUN_overlay_17__021204a8(self, i, 0);
        }
    }
    *(s32 *)(self + 0) += 1;
}

void FUN_overlay_17__02120660(u8 *self, int idx, int blink_en, int talk_en, int dim) {
    u8 *slot = self + idx * 40;
    int eye_open = 1;
    if (blink_en == 1) {
        s32 t = *(s32 *)(slot + 36);
        if (t == 0) {
            DAT_0211c844[0] = DAT_0211c844[1] * DAT_0211c844[0] + DAT_0211c844[2];
            u32 hi = (u32)(DAT_0211c844[0] >> 32);
            u32 r90 = (u32)(((u64)hi * 90ULL) >> 32);
            *(s32 *)(slot + 36) = (s32)(r90 + 60u);
        } else if ((u32)t < 5u) {
            eye_open = 0;
        }
        *(s32 *)(slot + 36) -= 1;
    }
    int mouth = 1;
    if (talk_en == 1) {
        s32 fr = *(s32 *)(self + 0);
        if ((((fr / 5) % 2) + ((fr / 7) % 2)) == 0) {
            mouth = 0;
        }
    }
    u32 tint = (dim == 1) ? 0xffc8c8c8u : 0xffffffffu;
    void *o0 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 8));
    if (o0) {
        s32 pos = *(s32 *)(slot + 16);
        FUN_overlay_17__0211e95c(o0, pos, 6, eye_open);
        FUN_overlay_17__0211e95c(o0, pos, 8, mouth);
        FUN_overlay_17__0211e998(o0, pos, 0, tint);
    }
    void *o1 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 12));
    if (o1) {
        int j;
        for (j = 0; j < 3; j++) {
            FUN_overlay_17__0211e95c(o1, j, 6, 1);
            FUN_overlay_17__0211e95c(o1, j, 8, 1);
        }
    }
}

void FUN_overlay_17__02120780(u8 *self, int idx) {
    u8 *mgr = (u8 *)FUN_overlay_17__02120980();
    s32 fast = *(s32 *)(mgr + 36);
    u8 *slot = self + idx * 40;
    s32 st = *(s32 *)(slot + 40);
    s32 a = *(s32 *)(slot + 32);
    if (st == 2) {
        if (fast == 1) a = 0;
        else { a -= 64; if (a < 0) a = 0; }
        *(s32 *)(slot + 32) = a;
    } else {
        if (fast == 1) a = 255;
        else { a += 40; if (a > 255) a = 255; }
        *(s32 *)(slot + 32) = a;
        if (a == 255) *(s32 *)(slot + 40) = 1;
    }
    void *o0 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 8));
    if (o0) {
        s32 alpha = *(s32 *)(slot + 32);
        if (*(s32 *)(slot + 40) == 3) {
            s32 inv = 255 - alpha;
            alpha = 255 - ((inv * inv) >> 8);
        }
        FUN_overlay_17__0211e998(o0, *(s32 *)(slot + 16), 0, (((u32)alpha) << 24) + 0x00ffffffu);
    }
    void *o1 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 12));
    if (o1) {
        s32 cur_st = *(s32 *)(slot + 40);
        s32 cur_a = *(s32 *)(slot + 32);
        s32 alpha = 255 - cur_a;
        if (cur_st == 3) {
            alpha = 255 - ((cur_a * cur_a) >> 8);
        } else if (cur_st == 2) {
            alpha = 0;
        }
        int j;
        for (j = 0; j < 3; j++) {
            FUN_overlay_17__0211e998(o1, j, 0, (((u32)alpha) << 24) + 0x00ffffffu);
        }
    }
}

void FUN_overlay_17__02120874(u8 *self, int idx) {
    s32 qx = 0, qy = 0;
    FUN_overlay_17__02120c90((u8 *)FUN_overlay_17__02120980(), &qx, &qy);
    if (qy < 0) qy = -qy;
    u8 *slot = self + idx * 40;
    s32 st = *(s32 *)(slot + 40);
    if (st == 0 || st == 2) {
        s32 shift = (255 - *(s32 *)(slot + 32)) >> 5;
        s32 pos = *(s32 *)(slot + 16);
        if (pos == 0) qx += shift;
        else if (pos == 1) qx -= shift;
    }
    s32 qx2 = qx;
    if (*(s32 *)(slot + 40) == 4) {
        s32 a = *(s32 *)(slot + 32);
        s32 s1 = (255 - a) >> 5;
        s32 s2 = a >> 5;
        s32 pos = *(s32 *)(slot + 16);
        if (pos == 0) { qx = qx2 - s1; qx2 = qx2 + s2; }
        else if (pos == 1) { qx = qx2 + s1; qx2 = qx2 - s2; }
        else if (pos == 2) {
            s32 prev = *(s32 *)(slot + 24);
            if (prev == 0) { qx = qx2 + s1; qx2 = qx2 - s2; }
            else if (prev == 1) { qx = qx2 - s1; qx2 = qx2 + s2; }
        }
    }
    void *o0 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 8));
    if (o0) FUN_overlay_17__0211e984(o0, *(s32 *)(slot + 16), 0, qx, qy);
    void *o1 = FUN_overlay_17__0211e7a8(*(u32 *)(slot + 12));
    if (o1) {
        int j;
        for (j = 0; j < 3; j++) FUN_overlay_17__0211e984(o1, j, 0, qx2, qy);
    }
}

int FUN_overlay_17__02120964(u8 *self, int idx) {
    u8 *slot = self + idx * 40;
    if (*(s32 *)(slot + 40) == 2 && *(s32 *)(slot + 32) == 0) return 0;
    return 1;
}

/* ============================================================================
 * EventManager Core (0x02120988..0x02120f56)
 * ============================================================================ */
void FUN_overlay_17__02120988(u8 *self) {
    void *p;
    FUN_02090ba8();
    *(s32 *)(self + 64) = FUN_020c1814();
    *(s32 *)(self + 68) = FUN_020c1814();
    FUN_overlay_17__0211e640();

    p = FUN_020ba894(0xa244u);
    if (p) p = FUN_overlay_17__02123b54((u8 *)p);
    *(void **)(self + 0) = p;

    p = FUN_020ba894(8u);
    if (p) p = FUN_overlay_17__021200dc((u8 *)p, DAT_overlay_17__021250a0[4], DAT_overlay_17__021250a0[3]);
    *(void **)(self + 4) = p;

    p = FUN_020ba894(0xda8u);
    if (p) {
        extern void *FUN_overlay_17__02121578(u8 *);
        p = FUN_overlay_17__02121578((u8 *)p);
    }
    *(void **)(self + 12) = p;

    p = FUN_020ba894(0x534u);
    if (p) p = FUN_overlay_17__021201b4((u8 *)p);
    *(void **)(self + 16) = p;

    p = FUN_020ba894(40u);
    if (p) p = FUN_overlay_17__0211fc80((u8 *)p);
    *(void **)(self + 8) = p;

    p = FUN_020ba894(16u);
    if (p) {
        extern void *FUN_overlay_17__0212127c(u8 *);
        p = FUN_overlay_17__0212127c((u8 *)p);
    }
    *(void **)(self + 20) = p;

    p = FUN_020ba894(12u);
    if (p) {
        extern void *FUN_overlay_17__0212149c(u8 *);
        p = FUN_overlay_17__0212149c((u8 *)p);
    }
    *(void **)(self + 24) = p;
}

void FUN_overlay_17__02120a28(u8 *self) {
    extern void *FUN_overlay_17__021214ac(u8 *);
    extern void *FUN_overlay_17__021218cc(u8 *);
    void *p;

    p = *(void **)(self + 24);
    if (p) { FUN_overlay_17__021214ac((u8 *)p); FUN_020ba8ac(p); *(void **)(self + 24) = (void *)0; }

    p = *(void **)(self + 20);
    if (p) { FUN_overlay_17__0212128c(p); FUN_020ba8ac(p); *(void **)(self + 20) = (void *)0; }

    p = *(void **)(self + 8);
    if (p) { FUN_overlay_17__0211fca0((u8 *)p); FUN_020ba8ac(p); *(void **)(self + 8) = (void *)0; }

    p = *(void **)(self + 16);
    if (p) { FUN_overlay_17__021201e4((u8 *)p); FUN_020ba8ac(p); *(void **)(self + 16) = (void *)0; }

    p = *(void **)(self + 12);
    if (p) { FUN_overlay_17__021218cc((u8 *)p); FUN_020ba8ac(p); *(void **)(self + 12) = (void *)0; }

    p = *(void **)(self + 4);
    if (p) { FUN_overlay_17__02120134((u8 *)p); FUN_020ba8ac(p); *(void **)(self + 4) = (void *)0; }

    p = *(void **)(self + 0);
    if (p) {
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        *(void **)(self + 0) = (void *)0;
    }
    FUN_overlay_17__0211e658();
    FUN_02090bd4();
}

void FUN_overlay_17__02120ad8(u8 *self) {
    FUN_overlay_17__02120d08(self);
    if (*(void **)(self + 0)) {
        FUN_overlay_17__02123d94(*(u8 **)(self + 0), *(s32 *)(self + 36));
        FUN_overlay_17__02123c60(*(u8 **)(self + 0));
    }
    FUN_overlay_17__02120cd4(self);
    if (*(void **)(self + 8))  FUN_overlay_17__0211fcbc(*(u8 **)(self + 8));
    if (*(void **)(self + 4))  FUN_overlay_17__02120168(*(u8 **)(self + 4));
    if (*(void **)(self + 16)) FUN_overlay_17__0212021c(*(u8 **)(self + 16));
    if (*(void **)(self + 20)) FUN_overlay_17__021212b0(*(u8 **)(self + 20));
    if (*(void **)(self + 12)) FUN_overlay_17__0212193c(*(u8 **)(self + 12));
    if (*(void **)(self + 24)) FUN_overlay_17__021214c0(*(u8 **)(self + 24));
    if (*(s32 *)(self + 60) == 1) {
        if (FUN_020872c4(FUN_02086e3c()) == 0u) {
            *(s32 *)(self + 60) = 0;
            if (*(void **)(self + 0)) {
                FUN_overlay_17__02123d6c(*(void **)(self + 0), 0);
            }
        }
    }
    if (*(s32 *)(self + 72) == 1) {
        FUN_020c1d7c(*(s32 *)(self + 80), *(s32 *)(self + 84), 0, 0u, *(s32 *)(self + 76));
    }
}

int FUN_overlay_17__02120b74(u8 *self, s32 event_id) {
    int sz = 0;
    const char *list_path = (const char *)(unsigned long)DAT_overlay_17__021250a0[2];
    void *file_buf = FUN_020ba374(list_path, &sz, 16);
    if (!file_buf) return 0;
    u8 *rows = (u8 *)FUN_020ba440(file_buf);
    if (rows) {
        int i = 0;
        for (;;) {
            u8 *row = rows + i * 72;
            s32 rid = *(s32 *)(row + 0);
            if (rid < 0) break;
            if (rid == event_id) {
                char txt_path[64];
                char scr_path[64];
                if (*(void **)(self + 12)) {
                    FUN_020038ec(txt_path, 64u, (const char *)(unsigned long)DAT_overlay_17__021250a0[1], (const char *)(row + 36));
                    FUN_overlay_17__02121a38(*(u8 **)(self + 12),
                        (const char *)(unsigned long)DAT_overlay_17__021250a0[0],
                        txt_path,
                        *(u32 *)(row + 68));
                }
                if (*(void **)(self + 0)) {
                    FUN_020038ec(scr_path, 64u, (const char *)(unsigned long)DAT_overlay_17__021250a0[6], (const char *)(row + 4));
                    if (FUN_020ba288(scr_path) >= 0) {
                        FUN_overlay_17__02123c9c(*(u8 **)(self + 0), scr_path, 1, 1);
                    } else {
                        FUN_020038ec(scr_path, 64u, (const char *)(unsigned long)DAT_overlay_17__021250a0[5], (const char *)(row + 4));
                        FUN_overlay_17__02123c9c(*(u8 **)(self + 0), scr_path, 0, 1);
                    }
                }
                break;
            }
            i++;
        }
    }
    FUN_020ba8c4(file_buf);
    return 1;
}

void FUN_overlay_17__02120c3c(u8 *self) {
    if (*(void **)(self + 12)) FUN_overlay_17__02121a70(*(u8 **)(self + 12));
}

int FUN_overlay_17__02120c4c(u8 *self) {
    u8 *scr = *(u8 **)(self + 0);
    if (scr && *(s32 *)(scr + 0x9d28) == 1) return 1;
    return 0;
}

int FUN_overlay_17__02120c68(u8 *self) {
    u8 *msg = *(u8 **)(self + 12);
    if (!msg) return -1;
    return FUN_overlay_17__02121c78(msg);
}

int FUN_overlay_17__02120c7c(u8 *self) {
    u8 *msg = *(u8 **)(self + 12);
    if (!msg) return -1;
    return FUN_overlay_17__02121c90(msg);
}

int FUN_overlay_17__02120c90(u8 *self, s32 *out_x, s32 *out_y) {
    *out_x = *(s32 *)(self + 52);
    *out_y = *(s32 *)(self + 56);
    return *(s32 *)(self + 44);
}

void FUN_overlay_17__02120cd4(u8 *self) {
    if (*(s32 *)(self + 44) == 1) {
        s32 amp = *(s32 *)(self + 48);
        if (amp > 0) {
            *(s32 *)(self + 52) = (s32)FUN_02035b60((u32)(amp * 2)) - amp;
            *(s32 *)(self + 56) = (s32)FUN_02035b60((u32)(amp * 2)) - amp;
            return;
        }
    }
    *(s32 *)(self + 52) = 0;
    *(s32 *)(self + 56) = 0;
}

void FUN_overlay_17__02120d08(u8 *self) {
    *(s32 *)(self + 36) = 0;
    *(s32 *)(self + 28) = 0;
    *(s32 *)(self + 32) = 0;
    *(s32 *)(self + 40) = 0;
    s32 v = FUN_020bbfa8(0x400u);
    *(s32 *)(self + 36) = v;
    if (v == 1) return;
    v = FUN_020bbf6c(1u);
    *(s32 *)(self + 28) = v;
    if (v == 1) return;
    v = FUN_020bbf6c(0x800u);
    *(s32 *)(self + 40) = v;
    if (v == 1) return;
    *(s32 *)(self + 32) = FUN_020bbf6c(2u);
}

void FUN_overlay_17__02120db8(u8 *self) {
    if (*(void **)(self + 0)) FUN_overlay_17__02123d6c(*(void **)(self + 0), 0);
}

void FUN_overlay_17__02120ee0(u8 *self) {
    *(s32 *)(self + 44) = 0;
    *(s32 *)(self + 48) = 0;
}
void FUN_overlay_17__02120ee8(u8 *self) { if (*(void **)(self + 20)) FUN_overlay_17__02121304(*(u8 **)(self + 20)); }
void FUN_overlay_17__02120ef8(u8 *self) { if (*(void **)(self + 20)) FUN_overlay_17__02121358(*(u8 **)(self + 20)); }
void FUN_overlay_17__02120f08(u8 *self) { if (*(void **)(self + 20)) FUN_overlay_17__0212136c(*(void **)(self + 20)); }
void FUN_overlay_17__02120f18(u8 *self) { if (*(void **)(self + 20)) FUN_overlay_17__021213c0(*(void **)(self + 20)); }
void FUN_overlay_17__02120f28(u8 *self, int state) { if (*(void **)(self + 24)) FUN_overlay_17__0212150c(*(void **)(self + 24), state); }
void FUN_overlay_17__02120f38(u8 *self) { if (*(void **)(self + 24)) FUN_overlay_17__02121564(*(u8 **)(self + 24)); }
void FUN_overlay_17__02120f48(u8 *self, int mode) { if (*(void **)(self + 20)) FUN_overlay_17__021213d4(*(void **)(self + 20), mode); }

/* ============================================================================
 * Weather / Effect & Stage Title Overlays (0x0212127c..0x02121576)
 * ============================================================================ */
void *FUN_overlay_17__0212127c(u8 *self) {
    int i;
    for (i = 0; i < 4; i++) *(s32 *)(self + i * 4) = -1;
    return self;
}

void FUN_overlay_17__021212b0(u8 *self) {
    int i;
    for (i = 0; i < 4; i++) {
        s32 h = *(s32 *)(self + i * 4);
        if (h == -1) continue;
        u8 *obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
        if (!obj) continue;
        if (*(u32 *)(obj + 0x2ba4) != 0u) {
            FUN_overlay_17__0211fbb0(obj);
            FUN_overlay_17__0211fc64(obj);
        } else {
            FUN_overlay_17__0211e784((u32)h);
            *(s32 *)(self + i * 4) = -1;
        }
    }
}

void FUN_overlay_17__02121304(u8 *self) {
    if (*(s32 *)(self + 8) != -1 || *(s32 *)(self + 12) != -1) return;
    s32 h = FUN_overlay_17__0211e6a8(0x54000u, 0x6800u,
        (const void *)(unsigned long)DAT_overlay_17__021251f8[3],
        (const void *)(unsigned long)DAT_overlay_17__021251f8[7],
        (const void *)(unsigned long)DAT_overlay_17__021251f8[2], 0u);
    *(s32 *)(self + 8) = h;
    u8 *obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
    if (obj) {
        FUN_overlay_17__0211e928(obj, 0, 1);
        *(u32 *)(obj + 0x2ba8) = 168u;
    }
}

void FUN_overlay_17__02121358(u8 *self) {
    FUN_overlay_17__0211e784(*(u32 *)(self + 8));
    *(s32 *)(self + 8) = -1;
}

void *FUN_overlay_17__0212149c(u8 *self) {
    *(s32 *)(self + 0) = -1;
    *(s32 *)(self + 4) = 0;
    *(s32 *)(self + 8) = 0;
    return self;
}

void *FUN_overlay_17__021214ac(u8 *self) {
    FUN_overlay_17__0211e784(*(u32 *)(self + 0));
    *(s32 *)(self + 0) = -1;
    return self;
}

void FUN_overlay_17__021214c0(u8 *self) {
    FUN_overlay_17__02120980();
    s32 a = *(s32 *)(self + 4) + 40;
    if (a > 255) a = 255;
    *(s32 *)(self + 4) = a;
    s32 h = *(s32 *)(self + 0);
    if (h != -1) {
        void *obj = FUN_overlay_17__0211e7a8((u32)h);
        if (obj) {
            FUN_overlay_17__0211e998(obj, *(s32 *)(self + 8), 0, (((u32)a) << 24) + 0x00ffffffu);
            FUN_overlay_17__0211fbb0(obj);
            FUN_overlay_17__0211fc64(obj);
        }
    }
}

void FUN_overlay_17__02121564(u8 *self) {
    FUN_overlay_17__0211e784(*(u32 *)(self + 0));
    *(s32 *)(self + 0) = -1;
}

/* ============================================================================
 * Dialogue Window, Typewriter, Choice Box & Backlog (0x02121578..0x02122398)
 * ============================================================================ */
void *FUN_overlay_17__02121578(u8 *self) {
    int i;
    u8 desc[32];
    FUN_020c3564(self + 0);
    FUN_020c3564(self + 60);
    FUN_020c3564(self + 120);
    FUN_020c3564(self + 180);

    *(s32 *)(self + 260) = 0;
    *(s32 *)(self + 264) = 0;
    *(s32 *)(self + 268) = -1;
    *(s32 *)(self + 272) = -1;
    *(s32 *)(self + 276) = -1;
    *(s32 *)(self + 280) = -1;
    *(s32 *)(self + 284) = -1;
    *(s32 *)(self + 288) = 0;
    *(s32 *)(self + 292) = 0;
    *(s32 *)(self + 560) = 0;
    self[304] = 0;
    *(s32 *)(self + 296) = 0;
    *(s32 *)(self + 300) = 0;
    *(s32 *)(self + 564) = 0;
    *(s32 *)(self + 568) = 0;
    *(s32 *)(self + 572) = 0;
    *(s32 *)(self + 576) = 0;
    *(s32 *)(self + 580) = 0;
    self[588] = 0;
    *(s32 *)(self + 584) = 0;
    *(s32 *)(self + 844) = 0;
    *(s32 *)(self + 3472) = 0;
    *(s32 *)(self + 3476) = 0;
    *(s32 *)(self + 3480) = 0;
    *(s32 *)(self + 3484) = 0;
    *(s32 *)(self + 3488) = 0;
    *(s32 *)(self + 3492) = 0;

    for (i = 0; i < 10; i++) {
        self[872 + i * 256] = 0;
        *(s32 *)(self + 0xd68 + i * 4) = 0;
    }
    for (i = 0; i < 5; i++) *(s32 *)(self + 240 + i * 4) = -1;
    for (i = 0; i < 6; i++) *(s32 *)(self + 848 + i * 4) = 0;

    memcpy(desc, DAT_overlay_17__02124f04, 32);
    FUN_020c35ac(self + 60, 0);
    FUN_020c35d4(self + 60, desc);
    FUN_020c38f0(self + 60, 0);

    memcpy(desc, DAT_overlay_17__02124f24, 32);
    FUN_020c35ac(self + 0, 0);
    FUN_020c35d4(self + 0, desc);
    FUN_020c38f0(self + 0, 0);

    memcpy(desc, DAT_overlay_17__02124f44, 32);
    FUN_020c35ac(self + 120, 0);
    FUN_020c35d4(self + 120, desc);
    FUN_020c38f0(self + 120, 0);

    memcpy(desc, DAT_overlay_17__02124ee4, 32);
    FUN_020c35ac(self + 180, 0);
    FUN_020c35d4(self + 180, desc);
    FUN_020c38f0(self + 180, 0);

    /* Window sprites [1..4] and [0] */
    s32 h;
    u8 *obj;
    h = FUN_overlay_17__0211e6a8(0x50000u, 0x6400u,
        (const void *)(unsigned long)DAT_overlay_17__021253dc[0],
        (const void *)(unsigned long)DAT_overlay_17__021253dc[2],
        (const void *)(unsigned long)DAT_overlay_17__021253dc[1], 0u);
    *(s32 *)(self + 244) = h;
    obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
    if (obj) {
        FUN_overlay_17__0211e8dc(obj, 1);
        FUN_overlay_17__0211e928(obj, 0, 0);
        *(u32 *)(obj + 920) = 0xa000u;
        *(u32 *)(obj + 0x2ba8) = 84u;
    }

    h = FUN_overlay_17__0211e6a8(0x50000u, 0x6400u,
        (const void *)(unsigned long)DAT_overlay_17__021253dc[0], (const void *)0, (const void *)0, 0u);
    *(s32 *)(self + 248) = h;
    obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
    if (obj) {
        FUN_overlay_17__0211e8dc(obj, 2);
        FUN_overlay_17__0211e928(obj, 0, 1);
        *(u32 *)(obj + 0x2ba8) = 68u;
    }

    h = FUN_overlay_17__0211e6a8(0x50000u, 0x6400u,
        (const void *)(unsigned long)DAT_overlay_17__021253dc[0], (const void *)0, (const void *)0, 0u);
    *(s32 *)(self + 252) = h;
    obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
    if (obj) {
        FUN_overlay_17__0211e8dc(obj, 3);
        FUN_overlay_17__0211e928(obj, 0, 0);
        *(u32 *)(obj + 0x2ba8) = 52u;
    }

    h = FUN_overlay_17__0211e6a8(0x50000u, 0x6400u,
        (const void *)(unsigned long)DAT_overlay_17__021253dc[0], (const void *)0, (const void *)0, 0u);
    *(s32 *)(self + 256) = h;
    obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
    if (obj) {
        FUN_overlay_17__0211e8dc(obj, 4);
        FUN_overlay_17__0211e928(obj, 0, 1);
        FUN_overlay_17__0211e984(obj, 0, 0, 128, 35);
        *(u32 *)(obj + 0x2ba8) = 36u;
    }

    h = FUN_overlay_17__0211e6a8(0x50000u, 0x6400u,
        (const void *)(unsigned long)DAT_overlay_17__021253dc[0], (const void *)0, (const void *)0, 0u);
    *(s32 *)(self + 240) = h;
    obj = (u8 *)FUN_overlay_17__0211e7a8((u32)h);
    if (obj) {
        FUN_overlay_17__0211e8dc(obj, 0);
        FUN_overlay_17__0211e928(obj, 0, 0);
        *(u32 *)(obj + 0x2ba8) = 100u;
        FUN_overlay_17__0211e95c(obj, 3, 0, 1);
        FUN_overlay_17__0211e95c(obj, 1, 0, 1);
        FUN_overlay_17__0211e95c(obj, 2, 0, 1);
        FUN_overlay_17__0211e95c(obj, 0, 0, 1);
    }
    return self;
}

void *FUN_overlay_17__021218cc(u8 *self) {
    int i;
    FUN_020c38f0(self + 60, 0);
    FUN_020c38f0(self + 0, 0);
    FUN_020c38f0(self + 120, 0);
    FUN_020c38f0(self + 180, 0);
    for (i = 0; i < 5; i++) {
        s32 h = *(s32 *)(self + 240 + i * 4);
        if (h != -1) {
            FUN_overlay_17__0211e784((u32)h);
            *(s32 *)(self + 240 + i * 4) = -1;
        }
    }
    FUN_020c3578(self + 180);
    FUN_020c3578(self + 120);
    FUN_020c3578(self + 60);
    FUN_020c3578(self + 0);
    return self;
}

void FUN_overlay_17__0212193c(u8 *self) {
    *(u32 *)(self + 0xd98) = 0u;
    *(u32 *)(self + 0xd9c) = 0u;
    *(u32 *)(self + 0xda0) = 0u;
    *(u32 *)(self + 0xda4) = 0u;
    s32 mode = *(s32 *)(self + 260);
    if (mode == 1) FUN_overlay_17__02121d90(self);
    else if (mode == 2) FUN_overlay_17__02121fc4(self);
    else if (mode == 3) FUN_overlay_17__021221f4(self);

    u8 *o1 = (u8 *)FUN_overlay_17__0211e7a8(*(u32 *)(self + 244));
    if (o1) {
        FUN_overlay_17__0211fbb0(o1);
        FUN_overlay_17__0211fc64(o1);
        if (*(s32 *)(o1 + 916) == 0 && *(s32 *)(o1 + 920) >= 0xa000) {
            *(u32 *)(self + 0xda4) = 1u;
        }
    }
    void *o0 = FUN_overlay_17__0211e7a8(*(u32 *)(self + 240));
    if (o0) {
        FUN_overlay_17__0211fbb0(o0);
        FUN_overlay_17__0211fc64(o0);
    }
    void *o2 = FUN_overlay_17__0211e7a8(*(u32 *)(self + 248));
    if (o2) {
        FUN_overlay_17__0211e95c(o2, 0, 0, (*(u32 *)(self + 0xd98) == 0u) ? 1 : 0);
        FUN_overlay_17__0211e95c(o2, 1, 0, (*(u32 *)(self + 0xd9c) == 0u) ? 1 : 0);
        FUN_overlay_17__0211e95c(o2, 2, 0, (*(u32 *)(self + 0xda0) == 0u) ? 1 : 0);
        FUN_overlay_17__0211fbb0(o2);
        FUN_overlay_17__0211fc64(o2);
    }
}

void FUN_overlay_17__02121a38(u8 *self, const char *p1, const char *p2, u32 flags) {
    void *mgr = FUN_0208f068();
    if (!mgr) return;
    *(s32 *)(self + 272) = FUN_0208ef48(mgr, p1, 1u);
    *(s32 *)(self + 268) = FUN_0208ef48(mgr, p2, 0u);
    *(u32 *)(self + 264) = flags;
}

void FUN_overlay_17__02121a70(u8 *self) {
    void *mgr = FUN_0208f068();
    if (!mgr) return;
    FUN_0208efd4(mgr, *(s32 *)(self + 272));
    *(s32 *)(self + 272) = -1;
    FUN_0208efd4(mgr, *(s32 *)(self + 268));
    *(s32 *)(self + 268) = -1;
    *(u32 *)(self + 264) = 0u;
}

int FUN_overlay_17__02121c78(u8 *self) {
    if (*(s32 *)(self + 292) == 0) return -1;
    return *(s32 *)(self + 276);
}

int FUN_overlay_17__02121c90(u8 *self) {
    if (*(s32 *)(self + 260) == 1) return *(s32 *)(self + 276);
    return 0;
}

extern int g_psz_verify_dialog_capture;

/* Read the live choice window. ov017 still owns the input lock, selection,
 * history and branching. 02121b80 fills one line per entry (up to six). */
static int story_query_choices(PszFrontendUiState *out, const u8 *msg) {
    int count = *(const s32 *)(msg + 568);
    int selected = *(const s32 *)(msg + 572);
    if (count < 1 || count > 6 || selected < 0 || selected > count) return 0;
    int rows = 0, len = 0;
    for (int i = 0; i < 255 && msg[588 + i]; i++) {
        u8 c = msg[588 + i];
        if (c == '\r') continue;
        if (c == '\n') rows++;
        else if (c < 32 || c > 126) return 0;
        out->story_choices[len++] = (char)c;
    }
    if (!len) return 0;
    if (out->story_choices[len-1] != '\n') rows++;
    if (rows != count) return 0;
    out->story_choices[len] = 0;
    out->item_count = count;
    out->cursor = selected;
    out->can_input = *(const s32 *)(msg + 564) == 2 && *(const s32 *)(msg + 576) >= 10;
    out->story_confirmed = *(const s32 *)(msg + 564) == 3;
    return 1;
}

/* The last question is still in the message buffer during the response.
 * Keep it above the speaker. Backlog and special controls stay native. */
void psz_ov017_query_dialog(PszFrontendUiState *out) {
    u8 *em = (u8 *)FUN_overlay_17__02120980();
    u8 *msg = em ? *(u8 **)(em + 12) : (u8 *)0;
    out->story_speaker = 0;
    out->story_position = -1;
    out->story_choices[0] = 0;
    out->story_confirmed = 0;
    out->story_between = msg && *(s32 *)(msg + 260) == 0;
    u8 *actors = em ? *(u8 **)(em + 16) : (u8 *)0;
    out->story_cast = 0;
    if (actors) for (int id = 1; id < 32; id++) {
        if (*(s32 *)(actors + id * 40 + 4)) out->story_cast |= 1u << id;
    }
    if (!msg) return;
    s32 mode = *(s32 *)(msg + 260);
    if (mode == 2) {
        if (!story_query_choices(out, msg)) return;
    } else if (mode != 1 || *(s32 *)(msg + 272) < 0 || *(s32 *)(msg + 296)) return;
    if (!msg[304]) return;
    int n = 0;
    while (n < 255 && msg[304 + n]) {
        u8 c = msg[304 + n];
        if (c == '\n' || c == '\r') c = ' ';
        if (c < 32 || c > 126) return;
        out->msg_text[n++] = (char)c;
    }
    out->msg_text[n] = 0;
    int name_id = *(s32 *)(msg + 280);
    const s8 *name = name_id >= 0 ? FUN_overlay_17__0212239c(msg, name_id) : (const s8 *)0;
    int i;
    /* The name table ends each printable run with a 0x01 control. */
    for (i = 0; name && i < 31 && name[i] && name[i] != 1; i++) {
        if (name[i] < 32 || name[i] > 126) { out->story_name[0] = 0; return; }
        out->story_name[i] = (char)name[i];
    }
    out->story_name[i] = 0;
    int id = *(s32 *)(msg + 276);
    out->story_speaker = id;
    out->story_position = actors && id > 0 && id < 33 && *(s32 *)(actors + id*40 + 4)
        ? *(s32 *)(actors + id*40 + 16) : -1;
    u32 cursor = *(u32 *)(msg + 288);
    out->story_visible = mode == 1 && cursor < (u32)n ? (int)cursor : n;
}

/* Read-only helper for headless verify_suite.c: reports exact ov017 choice box state
 * so multi-page NPC / tutorial menus deterministically select the exit/next option
 * without colliding with the 10-frame choice input lock.
 * Returns: 0=normal dialog, 1=choice ready (need UP to reach last option),
 *          2=choice ready on last option (press A), 3=choice animating/locked (wait). */
static int ov017_target_choice_idx(const u8 *text, s32 max_c) {
    /* Scan newline-separated option labels in self+588:
     * If the last option is "Previous page" (2-page City Info Desk NPC),
     * target max_c - 2 ("Nothing in particular.") instead of bouncing back. */
    if (max_c <= 1) return 0;
    int last_start = 0;
    int i = 0;
    for (i = 0; text[i] != 0 && i < 254; i++) {
        if (text[i] == '\n' && text[i + 1] != 0) {
            last_start = i + 1;
        }
    }
    const char *last = (const char *)(text + last_start);
    if (last[0] == 'P' && last[1] == 'r' && last[2] == 'e' && last[3] == 'v') {
        return (int)(max_c - 2);
    }
    return (int)(max_c - 1);
}

int psz_ov017_choice_state(void) {
    u8 *em = (u8 *)FUN_overlay_17__02120980();
    if (!em) return 0;
    u8 *self = *(u8 **)(em + 12);
    if (!self) return 0;
    if (*(s32 *)(self + 260) != 2) return 0;
    if (*(s32 *)(self + 564) != 2) return 3;
    if (*(s32 *)(self + 576) < 10) return 3;
    s32 cur = *(s32 *)(self + 572);
    s32 max_c = *(s32 *)(self + 568);
    s32 target = ov017_target_choice_idx(self + 588, max_c);
    if (cur != target) return 1;
    return 2;
}

static void ov017_verify_log_line(const char *tag, s32 spk, const u8 *raw) {
    char clean[256];
    char out[320];
    int i = 0, o = 0;
    while (raw[i] != 0 && i < 254 && o < 250) {
        u8 c = raw[i++];
        if (c == '\n') { clean[o++] = '\\'; clean[o++] = 'n'; }
        else if (c == '\r') { continue; }
        else { clean[o++] = (char)c; }
    }
    clean[o] = '\0';
    if (spk >= 0) {
        FUN_020038ec(out, sizeof(out), "[%s] spk=%d | %s", tag, spk, clean);
    } else {
        FUN_020038ec(out, sizeof(out), "[%s] %s", tag, clean);
    }
    psz_host_log((u32)(unsigned long)out);
}

void FUN_overlay_17__02121d90(u8 *self) {
    u8 *em = (u8 *)FUN_overlay_17__02120980();
    s32 fast = *(s32 *)(em + 36);
    s32 btn_a = *(s32 *)(em + 28);
    s32 btn_log = *(s32 *)(em + 40);
    int can_skip = (*(s32 *)(self + 296) == 0) ? 1 : 0;
    s32 typing = *(s32 *)(self + 292);

    if (g_psz_verify_dialog_capture && *(u32 *)(self + 288) == 0u && self[304] != 0) {
        ov017_verify_log_line("VERIFY DIALOG", *(s32 *)(self + 276), self + 304);
    }

    if ((btn_a || fast) && can_skip) {
        if (typing == 0) {
            FUN_overlay_17__02121f00(self, (const void *)(unsigned long)*(u32 *)(self + 560));
        } else {
            *(u32 *)(self + 288) = 0xfffu;
        }
    }

    u32 cursor = *(u32 *)(self + 288);
    if (cursor < 0x1000u) {
        u32 len = FUN_020c3f6c(self + 304, 254u);
        if (len >= 254u) len = 254u;
        if (cursor > len) {
            cursor = len;
            *(u32 *)(self + 292) = 0u;
            *(u32 *)(self + 288) = 0x1000u;
        }
        if (cursor < 255u) {
            u8 buf[256];
            u32 n1 = cursor + 1u;
            FUN_020c3f00(buf, self + 304, n1);
            buf[n1] = 0;
            FUN_020c3788(self + 180, buf, 0, 0, 9u);
            buf[cursor] = 0;
            FUN_020c3788(self + 0, buf, 0, 0, 2u);
            *(u32 *)(self + 288) += 1u;
        }
    }

    if (can_skip) {
        if (typing == 1 && fast == 0) {
            FUN_020c1d7c(0, 24, 0, 0u, -1);
        }
        if (typing == 0 && (btn_a || fast)) {
            FUN_020c193c(0, 2, 0, 0, -1);
        }
        if (btn_log == 1 && *(s32 *)(self + 292) == 0 && !g_ov017_inline_mode) {
            *(s32 *)(self + 260) = 3;
            FUN_020c193c(0, 4, 0, 0, -1);
        }
        if (fast == 1) {
            *(u32 *)(self + 0xd9c) = 1u;
        } else if (*(s32 *)(self + 292) == 0) {
            *(u32 *)(self + 0xd98) = 1u;
        }
    }
}

void FUN_overlay_17__02121fc4(u8 *self) {
    u8 *win = (u8 *)FUN_overlay_17__0211e7a8(*(u32 *)(self + 252));
    if (!win && !g_ov017_inline_mode) return;
    s32 st = *(s32 *)(self + 564);
    if (st == 1) {
        if (!win || *(u32 *)(win + 0x2ba4) == 0u) {
            *(s32 *)(self + 564) = 2;
            *(s32 *)(self + 576) = 0;
        }
    } else if (st == 2) {
        if (g_psz_verify_dialog_capture && *(s32 *)(self + 576) == 0 && self[588] != 0) {
            ov017_verify_log_line("VERIFY CHOICE", -1, self + 588);
        }
        if (*(s32 *)(self + 580) == 1) {
            FUN_020c3788(self + 120, self + 588, 0, *(s32 *)(self + 844), 2u);
            *(s32 *)(self + 580) = 1;
        }
        if (*(s32 *)(self + 576) < 10) {
            *(s32 *)(self + 576) += 1;
            goto update_win;
        }
        u8 *em = (u8 *)FUN_overlay_17__02120980();
        if (*(s32 *)(em + 28) == 1) {
            s32 cur = *(s32 *)(self + 572);
            s32 max_c = *(s32 *)(self + 568);
            if (cur == max_c) {
                FUN_020c193c(0, 5, 0, 0, -1);
            } else {
                FUN_020c193c(0, 0, 0, 0, -1);
                if (win) FUN_overlay_17__0211e928(win, 1, 0);
                FUN_020c38f0(self + 120, 0);
                *(s32 *)(self + 564) = 3;
                void *txt_ptr = FUN_overlay_17__021223cc(self, *(s32 *)(self + 848 + cur * 4));
                s32 hist_idx = *(s32 *)(self + 3472);
                FUN_overlay_17__021223f4(self, self + 872 + hist_idx * 256, 256u, &txt_ptr, 1);
                *(s32 *)(self + 0xd68 + hist_idx * 4) = 0;
                *(s32 *)(self + 3476) = hist_idx;
                *(s32 *)(self + 3472) = (hist_idx + 1) % 10;
            }
        } else if (*(s32 *)(em + 32) == 1) {
            FUN_020c193c(0, 5, 0, 0, -1);
        } else if (FUN_020bbf94(128u)) {
            s32 cur = *(s32 *)(self + 572) + 1;
            if (cur >= *(s32 *)(self + 568)) cur = 0;
            *(s32 *)(self + 572) = cur;
            FUN_020c193c(0, 2, 0, 0, -1);
        } else if (FUN_020bbf94(64u)) {
            s32 cur = *(s32 *)(self + 572) - 1;
            if (cur < 0) cur = *(s32 *)(self + 568) - 1;
            *(s32 *)(self + 572) = cur;
            FUN_020c193c(0, 2, 0, 0, -1);
        }
        void *cursor_obj = FUN_overlay_17__0211e7a8(*(u32 *)(self + 256));
        if (cursor_obj) {
            s32 cy = *(s32 *)(self + 844) + *(s32 *)(self + 572) * 10 + 35;
            FUN_overlay_17__0211e984(cursor_obj, 0, 0, 128, cy);
            FUN_overlay_17__0211fbb0(cursor_obj);
            FUN_overlay_17__0211fc64(cursor_obj);
        }
    } else if (st == 3) {
        if (!win || *(u32 *)(win + 0x2ba4) == 0u) {
            if (g_ov017_inline_mode) *(s32 *)(self + 260) = 0;
            FUN_overlay_17__02120db8((u8 *)FUN_overlay_17__02120980());
        }
    }
update_win:
    if (win) {
        FUN_overlay_17__0211fbb0(win);
        FUN_overlay_17__0211fc64(win);
    }
}

void FUN_overlay_17__021221f4(u8 *self) {
    int btn_exit = FUN_020bbf6c(0x0c03u);
    int btn_up = FUN_020bbf6c(64u);
    int btn_dn = FUN_020bbf6c(128u);
    int redraw = 0;
    const void *name_txt = (const void *)0;
    const void *body_txt = (const void *)0;

    if (btn_exit == 1) {
        *(s32 *)(self + 260) = 1;
        name_txt = FUN_overlay_17__0212239c(self, *(s32 *)(self + 280));
        body_txt = self + 304;
        *(s32 *)(self + 0xd94) = (*(s32 *)(self + 3472) + 9) % 10;
        redraw = 1;
        FUN_020c193c(0, 4, 0, 0, -1);
    } else if (btn_up == 1) {
        s32 prev = (*(s32 *)(self + 0xd94) + 9) % 10;
        if (prev != *(s32 *)(self + 3472) && self[872 + prev * 256] != 0) {
            *(s32 *)(self + 0xd94) = prev;
            name_txt = FUN_overlay_17__0212239c(self, *(s32 *)(self + 0xd68 + prev * 4));
            body_txt = self + 872 + prev * 256;
            redraw = 1;
            FUN_020c193c(0, 2, 0, 0, -1);
        }
    } else if (btn_dn == 1) {
        s32 next = (*(s32 *)(self + 0xd94) + 1) % 10;
        if (next != *(s32 *)(self + 3472)) {
            *(s32 *)(self + 0xd94) = next;
            name_txt = FUN_overlay_17__0212239c(self, *(s32 *)(self + 0xd68 + next * 4));
            body_txt = self + 872 + next * 256;
            redraw = 1;
            FUN_020c193c(0, 2, 0, 0, -1);
        }
    }

    if (redraw == 1) {
        u32 color = ((*(s32 *)(self + 0xd94) + 1) % 10 == *(s32 *)(self + 3472)) ? 2u : 5u;
        FUN_020c38f0(self + 60, 0);
        FUN_020c38f0(self + 0, 0);
        FUN_020c38f0(self + 180, 0);
        FUN_020c3788(self + 60, name_txt, 0, 0, color);
        FUN_020c3788(self + 0, body_txt, 0, 0, color);
        if (*(s32 *)(self + 260) == 3) {
            FUN_overlay_17__02121ca4(self, 0, 0x80000000u);
        } else {
            FUN_overlay_17__02121cd8(self, 0);
        }
    }
    *(u32 *)(self + 0xda0) = 1u;
}

/* ============================================================================
 * GameState 12 (ov017) Entry / Update / Exit (0x021225b8..0x0212271a)
 * ============================================================================ */
void FUN_overlay_17__021225b8(u32 a0, u32 a1, u32 a2, u32 a3) {
    volatile u16 *bg3cnt = (volatile u16 *)0x0400000eu;
    u16 cur = *bg3cnt & 67u;
    *bg3cnt = (u16)(cur | (a0 << 14) | (a1 << 7) | (a2 << 8) | (a3 << 2));
}

void FUN_overlay_17__021225dc(void) {
    volatile u32 *dispcnt = (volatile u32 *)0x04000000u;
    u32 layers = (*dispcnt >> 8) & 0x1fu;
    layers = (layers | 8u) & ~18u;
    *dispcnt = (*dispcnt & 0xffffe0ffu) | ((layers & 0x1fu) << 8);
    FUN_overlay_17__021225b8(0u, 0u, 16u, 5u);
    {
        volatile u16 *sub_bg3cnt = (volatile u16 *)0x0400100eu;
        *sub_bg3cnt = (u16)((*sub_bg3cnt & 67u) | (73u << 4));
    }
    FUN_overlay_17__02120988((u8 *)FUN_overlay_17__02120980());
    int ev_id = FUN_020793ac();
    if (ev_id == -1) ev_id = FUN_0207937c();
    psz_host_log_hex((u32)(unsigned long)"[GameState 12: ov017 Story Event] ENTER event_id", (u32)ev_id, (u32)FUN_02079394());
    FUN_overlay_17__02120b74((u8 *)FUN_overlay_17__02120980(), ev_id);
}

void FUN_overlay_17__02122650(void) {
    if (FUN_overlay_17__02120c4c((u8 *)FUN_overlay_17__02120980()) == 0) {
        int next_st = FUN_02079394();
        FUN_0200d3a4(FUN_0200d16c(), next_st, 0);
    }
    FUN_overlay_17__02120ad8((u8 *)FUN_overlay_17__02120980());
    FUN_overlay_17__02120b70();
}

void FUN_overlay_17__02122684(void) {
    psz_host_log((u32)(unsigned long)"[GameState 12: ov017 Story Event] EXIT");
    FUN_overlay_17__02120c3c((u8 *)FUN_overlay_17__02120980());
    FUN_overlay_17__02120a28((u8 *)FUN_overlay_17__02120980());
    int clear_vram = FUN_02079338();
    {
        volatile u16 *sub_bg0cnt = (volatile u16 *)0x04001008u;
        *sub_bg0cnt = (u16)((*sub_bg0cnt & 67u) | 128u);
    }
    FUN_0206557c(0u, FUN_0205e070(), 0x800);
    FUN_overlay_17__021225b8(0u, 1u, 16u, 5u);
    {
        volatile u32 *dispcnt = (volatile u32 *)0x04000000u;
        u32 layers = (*dispcnt >> 8) & 0x1fu;
        layers = (layers & ~8u) | 18u;
        *dispcnt = (*dispcnt & 0xffffe0ffu) | ((layers & 0x1fu) << 8);
    }
    if (clear_vram == 1) {
        FUN_0205df50();
        FUN_0205dae0(4);
        FUN_0206557c(0u, (void *)0x06200000u, 0x20000);
        FUN_0205dfc8();
        FUN_0205dbf8(128u);
        FUN_0206557c(0u, (void *)0x05000400u, 0x200);
    }
}

/* ============================================================================
 * ZBS/ZBB Visual Novel Script Engine (0x021237ec..0x02124192)
 * ============================================================================ */
void FUN_overlay_17__021237ec(u8 *self, const void *script) {
    FUN_overlay_17__02122c0c(self, script);
    self[0x9d3c] = 10;
    for (;;) {
        FUN_overlay_17__02122828(self);
        s8 tok = (s8)self[0x9d3c];
        if (tok == 0) break;
        if (FUN_02003e24((const char *)(self + 0x9d44), DAT_overlay_17__021268dc) == 0) {
            FUN_overlay_17__02122828(self);
            int bad = ((s8)self[0x9d3c] != (s8)(~126)) ? 1 : 0;
            void (**vt)(void *, int, const char *) = *(void (***)(void *, int, const char *))self;
            if (vt && vt[2]) vt[2](self, bad, DAT_overlay_17__021268e4);
            FUN_02003dd4((s8 *)(self + 0x9d44), (const s8 *)DAT_overlay_17__02126900, 2u);
            u8 *ent = FUN_overlay_17__02124144(self + 208, (const char *)(self + 0x9d44));
            if (ent) *(s32 *)(ent + 36) = *(s32 *)(self + 0x9d18) - 1;
        } else if (tok == (s8)(~121)) {
            FUN_overlay_17__02122828(self);
            int bad = ((s8)self[0x9d3c] != (s8)(~126)) ? 1 : 0;
            void (**vt)(void *, int, const char *) = *(void (***)(void *, int, const char *))self;
            if (vt && vt[2]) vt[2](self, bad, DAT_overlay_17__02126904);
            FUN_02003dd4((s8 *)(self + 0x9d44), (const s8 *)DAT_overlay_17__02126920, 2u);
            u8 *ent = FUN_overlay_17__02124144(self + 208, (const char *)(self + 0x9d44));
            if (ent) *(s32 *)(ent + 36) = *(s32 *)(self + 0x9d18) - 1;
        }
    }
}

void FUN_overlay_17__021238c0(u8 *self, const char *name, s8 kind, s32 val) {
    u8 *ent = FUN_overlay_17__02124144(self + 208, name);
    if (ent) {
        ent[32] = (u8)kind;
        *(s32 *)(ent + 36) = val;
    }
}

void FUN_overlay_17__021238dc(u8 *self) {
    char tmp[1024];
    int i, j;
    FUN_overlay_17__02124130(self + 208);
    FUN_overlay_17__021240d8(self);

    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126924, (s8)(~106), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__0212692c, (s8)(~123), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126930, (s8)(~122), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126938, (s8)(~121), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126940, (s8)(~120), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126948, (s8)(~119), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126950, (s8)(~118), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126958, (s8)(~117), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__0212695c, (s8)(~116), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126960, (s8)(~115), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126964, (s8)(~114), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126968, (s8)(~113), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__0212696c, (s8)(~112), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126970, (s8)(~111), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126974, (s8)(~110), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__0212697c, (s8)(~109), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126984, (s8)(~108), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126988, (s8)(~105), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126990, (s8)(~104), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__02126998, (s8)(~103), 0);
    FUN_overlay_17__021238c0(self, DAT_overlay_17__0212699c, (s8)(~102), 0);

    for (i = 0; i < 79; i++) {
        const char *src = (const char *)(unsigned long)DAT_overlay_17__02125ff8[i * 5];
        for (j = 0; j < 1024; j++) {
            s8 c = (s8)src[j];
            tmp[j] = (char)c;
            if (c == 0) break;
            tmp[j] = (char)FUN_overlay_17__02122754(c);
        }
        FUN_overlay_17__021238c0(self, tmp, (s8)(~107), i);
    }
    for (i = 0; i < 89; i++) {
        const char *src = (const char *)(unsigned long)DAT_overlay_17__02125d30[i * 2];
        s32 val = (s32)DAT_overlay_17__02125d30[i * 2 + 1];
        for (j = 0; j < 1024; j++) {
            s8 c = (s8)src[j];
            tmp[j] = (char)c;
            if (c == 0) break;
            tmp[j] = (char)FUN_overlay_17__02122754(c);
        }
        FUN_overlay_17__021238c0(self, tmp, (s8)(~125), val);
    }
}

void *FUN_overlay_17__02123b10(u8 *self, const char *path, int invert) {
    (void)self;
    FUN_020ba0bc();
    s32 sz = FUN_020ba288(path);
    char *buf = (char *)FUN_020ba8bc((u32)(sz + 1), 16);
    if (buf) {
        FUN_020ba2d4(path, buf);
        if (invert) {
            s32 i;
            for (i = 0; i < sz; i++) buf[i] = (char)(~((s8)buf[i]));
        }
        buf[sz] = 0;
    }
    return buf;
}

void *FUN_overlay_17__02123b54(u8 *self) {
    FUN_overlay_17__02123ff8(self);
    FUN_overlay_17__021240fc(self + 208);
    *(void **)(self + 0) = DAT_overlay_17__02125d10;
    *(void **)(self + 208) = DAT_overlay_17__02125d24;
    *(u32 *)(self + 0x9d14) = 0u;
    *(u32 *)(self + 0x9d18) = 0u;
    *(u32 *)(self + 0x9d1c) = 0u;
    *(u32 *)(self + 0x9d20) = 0u;
    *(u32 *)(self + 0x9d24) = 0u;
    *(u32 *)(self + 0x9d28) = 0u;
    *(u32 *)(self + 0x9d2c) = 0u;
    *(u32 *)(self + 0x9d30) = 0u;
    *(u32 *)(self + 0x9d34) = 0u;
    *(u32 *)(self + 0x9d38) = 0u;
    self[0x9d3c] = 0;
    self[0x9d3d] = 0;
    *(u32 *)(self + 0x9d40) = 0u;
    self[0x9d44] = 0;
    self[0xa144] = 0;
    return self;
}

void FUN_overlay_17__02123c60(u8 *self) {
    if (*(s32 *)(self + 0x9d28) == 0) return;
    s32 wait = *(s32 *)(self + 0x9d20) - 1;
    if (wait <= 0) wait = 0;
    *(s32 *)(self + 0x9d20) = wait;
    if (wait == 0) {
        FUN_overlay_17__02123d30(self);
    }
}

int FUN_overlay_17__02123c9c(u8 *self, const char *path, int invert, int run_async) {
    void *old = *(void **)(self + 0x9d14);
    if (old) {
        FUN_020ba8c4(old);
        *(void **)(self + 0x9d14) = (void *)0;
    }
    void *buf = FUN_overlay_17__02123b10(self, path, invert);
    *(void **)(self + 0x9d14) = buf;
    if (!buf) return 0;
    return FUN_overlay_17__02123ce0(self, buf, run_async);
}

int FUN_overlay_17__02123ce0(u8 *self, const void *script, int run_async) {
    if (!script) return 0;
    FUN_overlay_17__021238dc(self);
    FUN_overlay_17__021237ec(self, script);
    if (run_async == 1) {
        FUN_overlay_17__02122c0c(self, script);
        *(s32 *)(self + 0x9d28) = 1;
        return 0;
    }
    int r = FUN_overlay_17__02123788(self, script);
    *(s32 *)(self + 0x9d28) = (r == 0) ? 1 : 0;
    return r;
}

void FUN_overlay_17__02123d94(u8 *self, s32 fast) {
    *(s32 *)(self + 0x9d2c) = fast;
}

/* MI thunks (delta -0xd0) */
void *FUN_overlay_17__02123da0(u8 *self) { return FUN_overlay_17__02123c18(self - 0xd0); }
void  FUN_overlay_17__02123dbc(u8 *self, int enabled, const char *msg) { FUN_overlay_17__02122770(self - 0xd0, enabled, msg); }
void *FUN_overlay_17__02123dd8(u8 *self) { return FUN_overlay_17__02123bd8(self - 0xd0); }

void *FUN_overlay_17__02123ff8(u8 *self) {
    *(void **)(self + 0) = DAT_overlay_17__021269ac;
    FUN_0200c938(self + 4, 64);
    *(u32 *)(self + 68) = 0u;
    FUN_0200c938(self + 72, 64);
    *(u32 *)(self + 136) = 0u;
    FUN_0200c938(self + 140, 64);
    *(u32 *)(self + 204) = 0u;
    FUN_overlay_17__021240d8(self);
    return self;
}

void *FUN_overlay_17__02124040(u8 *self) {
    int i;
    *(void **)(self + 0) = DAT_overlay_17__021269ac;
    for (i = 0; i < 16; i++) {
        void *p = *(void **)(self + 140 + i * 4);
        if (p) {
            FUN_020ba8c4(p);
            *(void **)(self + 140 + i * 4) = (void *)0;
        }
    }
    return self;
}

void *FUN_overlay_17__02124070(u8 *self) {
    FUN_overlay_17__02124040(self);
    FUN_020ba8ac(self);
    return self;
}

void FUN_overlay_17__021240d8(u8 *self) {
    int i;
    *(u32 *)(self + 68) = 0u;
    *(u32 *)(self + 136) = 0u;
    *(u32 *)(self + 204) = 0u;
    for (i = 0; i < 16; i++) *(u32 *)(self + 140 + i * 4) = 0u;
}

void *FUN_overlay_17__021240fc(u8 *self) {
    *(void **)(self + 0) = DAT_overlay_17__02126ab0;
    FUN_02001540(self + 4, 0, 0x9c40u);
    return self;
}

void FUN_overlay_17__02124130(u8 *self) {
    FUN_02001540(self + 4, 0, 0x9c40u);
}

u8 *FUN_overlay_17__02124144(u8 *table, const char *key) {
    int h = FUN_overlay_17__02124254(table, key);
    int i;
    for (i = 0; i < 1000; i++) {
        int slot = (h + i) % 1000;
        if (slot < 0) slot += 1000;
        u8 *ent = table + 4 + slot * 40;
        if (ent[0] == 0) {
            FUN_02003d54((char *)ent, key, 32u);
            ent[31] = 0;
            return ent;
        }
    }
    return (u8 *)0;
}

/* ============================================================================
 * ZBS Built-in Script Command Callbacks (0x021243c4..0x02124c28)
 * ============================================================================ */
void FUN_overlay_17__021243c4(void *scr) {
    (void)scr;
    FUN_overlay_17__02120d6c(FUN_overlay_17__02120980(), 1);
}

void FUN_overlay_17__021244c0(void *scr) {
    s8 *sm = (s8 *)DAT_02108c64;
    FUN_overlay_17__02123df4(scr, sm ? (int)sm[21] : 0);
}

void FUN_overlay_17__021244d4(void *scr) {
    s8 *sm = (s8 *)DAT_02108c64;
    FUN_overlay_17__02123df4(scr, sm ? (int)sm[22] : 0);
}

void FUN_overlay_17__021244e8(void *scr) {
    FUN_0200d3a4(FUN_0200d16c(), 0, 0);
    FUN_overlay_17__02123d58(scr, 100);
}

void FUN_overlay_17__02124560(void *scr) {
    int idx = FUN_overlay_17__02123eec(scr);
    if (idx >= 0 && idx < 12) {
        u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
        FUN_overlay_17__02123df4(scr, (int)slot[3392 + idx]);
    }
}

void FUN_overlay_17__02124614(void *scr) {
    int val = FUN_overlay_17__02123eec(scr);
    int idx = FUN_overlay_17__02123eec(scr);
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    if (FUN_02078620(slot + 0xd4c, idx)) {
        u32 *bits = (u32 *)(slot + 0xd4c);
        int word = idx / 32;
        int bit = idx % 32;
        if (val != 0) bits[word] |= (1u << bit);
        else bits[word] &= ~(1u << bit);
    }
}

void FUN_overlay_17__02124684(void *scr) {
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    FUN_overlay_17__02123df4(scr, *(s32 *)(slot + 0xd38));
}

void FUN_overlay_17__021246a4(void *scr) {
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    *(s32 *)(slot + 0xd38) = FUN_overlay_17__02123eec(scr);
}

void FUN_overlay_17__021246c4(void *scr) {
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    FUN_overlay_17__02123df4(scr, *(s32 *)(slot + 0xd3c));
}

void FUN_overlay_17__021246e4(void *scr) {
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    *(s32 *)(slot + 0xd3c) = FUN_overlay_17__02123eec(scr);
}

void FUN_overlay_17__02124704(void *scr) {
    FUN_overlay_17__02123df4(scr, (int)((s8 *)DAT_0211a3c4)[13]);
}

void FUN_overlay_17__02124718(void *scr) {
    int a = FUN_overlay_17__02123eec(scr);
    int b = FUN_overlay_17__02123eec(scr);
    int c = FUN_overlay_17__02123eec(scr);
    int r = FUN_overlay_17__02120e50(FUN_overlay_17__02120980(), c, (u32)a, (u32)b, 2u);
    FUN_overlay_17__02123df4(scr, r);
    FUN_overlay_17__02123d58(scr, 10);
}

void FUN_overlay_17__02124800(void *scr) {
    int a = FUN_overlay_17__02123eec(scr);
    FUN_overlay_17__02120e78(FUN_overlay_17__02120980(), a, 2u);
}

void FUN_overlay_17__02124a08(void *scr) { (void)scr; FUN_overlay_17__02120ee0((u8 *)FUN_overlay_17__02120980()); }
void FUN_overlay_17__02124a14(void *scr) { (void)scr; FUN_overlay_17__02120f08((u8 *)FUN_overlay_17__02120980()); }
void FUN_overlay_17__02124a20(void *scr) { (void)scr; FUN_overlay_17__02120f18((u8 *)FUN_overlay_17__02120980()); }
void FUN_overlay_17__02124a2c(void *scr) { int a = FUN_overlay_17__02123eec(scr); FUN_overlay_17__02120f28((u8 *)FUN_overlay_17__02120980(), a); }
void FUN_overlay_17__02124a40(void *scr) { (void)scr; FUN_overlay_17__02120f38((u8 *)FUN_overlay_17__02120980()); }
void FUN_overlay_17__02124a4c(void *scr) { (void)scr; FUN_overlay_17__02120ee8((u8 *)FUN_overlay_17__02120980()); }
void FUN_overlay_17__02124a58(void *scr) { (void)scr; FUN_overlay_17__02120ef8((u8 *)FUN_overlay_17__02120980()); }
void FUN_overlay_17__02124a64(void *scr) {
    int a = FUN_overlay_17__02123eec(scr);
    FUN_overlay_17__02120f48((u8 *)FUN_overlay_17__02120980(), a);
    FUN_overlay_17__02123d58(scr, 15);
}

void FUN_overlay_17__02124bf8(void *scr) {
    FUN_overlay_17__02123df4(scr, (int)FUN_02084cc0(DAT_0211a51c));
}

void FUN_overlay_17__02124c10(void *scr) {
    s8 *slot = (s8 *)FUN_020870c4(FUN_02086e3c());
    FUN_overlay_17__02123df4(scr, (int)slot[33]);
}

/* ============================================================================
 * Live In-Engine Town NPC Dialog (runs retail ov017 VM + msg/choice inside ov004)
 * Keeps the 3D city world, NPCs, lighting, camera & BGM running live at 60 FPS!
 * ============================================================================ */
void FUN_overlay_17__02121214(int *p, int channel, int value, int b, int a) {
    if (g_ov017_inline_mode) return; /* keep live Dairon City BGM playing uninterrupted */
    if (channel == -1) FUN_020c183c(p[17]);
    else FUN_020c189c(0, channel);
    FUN_020c1a78(value, channel);
    p[18] = 1;
    p[19] = channel;
    p[20] = a;
    p[21] = b;
    FUN_020c1d7c(p[20], p[21], 0, 0u, p[19]);
}

void FUN_overlay_17__021211e8(void *self, u32 value) {
    (void)self;
    if (g_ov017_inline_mode) return; /* keep live Dairon City BGM playing uninterrupted */
    FUN_020c189c(0, 5);
    FUN_020c1aac(value, 5);
    FUN_020c18d8(value, 5);
}

void FUN_overlay_17__02121208(void) {
    if (g_ov017_inline_mode) return; /* never stop live Dairon City BGM */
    FUN_020c1988(0);
}

/* Override ov017 screen fade opcodes (0x02124914..0x02124980):
 * Always pop the script stack argument, but never fade the live 3D ov004 screen
 * to white/black while running inline town NPC dialog! */
void FUN_overlay_17__02124914(void *self) {
    int r = FUN_overlay_17__02123eec(self);
    if (g_ov017_inline_mode) return;
    FUN_020c2d94(0, 1, (r == 1) ? 1 : 2);
    FUN_overlay_17__02123d58(self, 15);
}

void FUN_overlay_17__02124938(void *self) {
    int r = FUN_overlay_17__02123eec(self);
    if (g_ov017_inline_mode) return;
    FUN_020c2d94(0, 2, (r == 1) ? 1 : 2);
    FUN_overlay_17__02123d58(self, 15);
}

void FUN_overlay_17__0212495c(void *self) {
    int r = FUN_overlay_17__02123eec(self);
    if (g_ov017_inline_mode) return;
    FUN_020c2d94(1, 1, (r == 1) ? 1 : 2);
    FUN_overlay_17__02123d58(self, 15);
}

void FUN_overlay_17__02124980(void *self) {
    int r = FUN_overlay_17__02123eec(self);
    if (g_ov017_inline_mode) return;
    FUN_020c2d94(1, 2, (r == 1) ? 1 : 2);
    FUN_overlay_17__02123d58(self, 15);
}

static void ov017_inline_init_canvas(u8 *c) {
    FUN_020c3564(c);
    FUN_020c35ac(c, 0);
    *(s32 *)(c + 0x2c) = 0;
    *(s32 *)(c + 0x30) = 0;
    FUN_02017d14(c + 4, (u32)(unsigned long)g_ov017_inline_scratch, 32, 16, 4);
    *(void **)(c + 0x1c) = (void *)(c + 4);
    *(void **)(c + 0x20) = FUN_020c39b4(FUN_020c3a1c());
    *(u32 *)(c + 0x24) = 0u;
    *(u32 *)(c + 0x28) = 1u;
    *(s32 *)(c + 0x38) = 1;
}

static void ov017_inline_msg_init(u8 *self) {
    int i;
    ov017_inline_init_canvas(self + 0);
    ov017_inline_init_canvas(self + 60);
    ov017_inline_init_canvas(self + 120);
    ov017_inline_init_canvas(self + 180);

    *(s32 *)(self + 260) = 0;
    *(s32 *)(self + 264) = 0;
    *(s32 *)(self + 268) = -1;
    *(s32 *)(self + 272) = -1;
    *(s32 *)(self + 276) = -1;
    *(s32 *)(self + 280) = -1;
    *(s32 *)(self + 284) = -1;
    *(s32 *)(self + 288) = 0;
    *(s32 *)(self + 292) = 0;
    *(s32 *)(self + 560) = 0;
    self[304] = 0;
    *(s32 *)(self + 296) = 0;
    *(s32 *)(self + 300) = 0;
    *(s32 *)(self + 564) = 0;
    *(s32 *)(self + 568) = 0;
    *(s32 *)(self + 572) = 0;
    *(s32 *)(self + 576) = 0;
    *(s32 *)(self + 580) = 0;
    self[588] = 0;
    *(s32 *)(self + 584) = 0;
    *(s32 *)(self + 844) = 0;
    *(s32 *)(self + 3472) = 0;
    *(s32 *)(self + 3476) = 0;
    *(s32 *)(self + 3480) = 0;
    *(s32 *)(self + 3484) = 0;
    *(s32 *)(self + 3488) = 0;
    *(s32 *)(self + 3492) = 0;
    for (i = 0; i < 10; i++) {
        self[872 + i * 256] = 0;
        *(s32 *)(self + 0xd68 + i * 4) = 0;
    }
    for (i = 0; i < 5; i++) *(s32 *)(self + 240 + i * 4) = -1;
    for (i = 0; i < 6; i++) *(s32 *)(self + 848 + i * 4) = 0;
}

int psz_inline_npc_active(void) {
    return g_ov017_inline_mode ? 1 : 0;
}

void psz_inline_npc_close(void) {
    u8 *em;
    void *p;
    if (!g_ov017_inline_mode) return;
    em = (u8 *)FUN_overlay_17__02120980();
    if (em) {
        FUN_overlay_17__02120c3c(em);
        p = *(void **)(em + 12);
        if (p) {
            FUN_020c3578((u8 *)p + 180);
            FUN_020c3578((u8 *)p + 120);
            FUN_020c3578((u8 *)p + 60);
            FUN_020c3578((u8 *)p + 0);
            FUN_020ba8ac(p);
            *(void **)(em + 12) = (void *)0;
        }
        p = *(void **)(em + 0);
        if (p) {
            void (**vt)(void *) = *(void (***)(void *))p;
            if (vt && vt[1]) vt[1](p);
            *(void **)(em + 0) = (void *)0;
        }
        *(s32 *)(em + 72) = 0;
    }
    g_ov017_inline_mode = 0;
}

int psz_inline_npc_open(int event_id, const s32 *npc_pos) {
    u8 *em;
    u8 *scr;
    u8 *msg;
    int step;
    if (g_ov017_inline_mode || g_ov017_inline_cooldown > 0 || psz_inline_shop_cam_active()) return 0;
    em = (u8 *)FUN_overlay_17__02120980();
    if (!em) return 0;
    FUN_02001540(em, 0, 88u);
    *(s32 *)(em + 64) = -1;
    *(s32 *)(em + 68) = -1;

    scr = (u8 *)FUN_020ba894(0xa244u);
    if (!scr) return 0;
    scr = (u8 *)FUN_overlay_17__02123b54(scr);
    *(void **)(em + 0) = scr;

    msg = (u8 *)FUN_020ba894(0xda8u);
    if (!msg) {
        void (**vt)(void *) = *(void (***)(void *))scr;
        if (vt && vt[1]) vt[1](scr);
        *(void **)(em + 0) = (void *)0;
        return 0;
    }
    ov017_inline_msg_init(msg);
    *(void **)(em + 12) = msg;

    g_ov017_inline_mode = 1;
    g_ov017_inline_eat_first = 2;
    if (npc_pos) {
        g_ov017_inline_npc_pos[0] = npc_pos[0];
        g_ov017_inline_npc_pos[1] = npc_pos[1];
        g_ov017_inline_npc_pos[2] = npc_pos[2];
    }

    FUN_overlay_17__02120b74(em, event_id);
    /* Fast-advance initial 2D-VN setup opcodes (bg/portrait/fade waits) so the
     * in-engine speech balloon opens immediately on frame 1. */
    for (step = 0; step < 64; step++) {
        if (FUN_overlay_17__02120c4c(em) == 0) {
            psz_inline_npc_close();
            return 0;
        }
        if (*(s32 *)(msg + 260) != 0) break;
        FUN_overlay_17__02123d94(scr, 1);
        FUN_overlay_17__02123c60(scr);
    }
    FUN_020c193c(0, 0, 0, 0, -1); /* crisp talk confirm chime */
    return 1;
}

void psz_inline_npc_tick(void) {
    u8 *em;
    u8 *scr;
    u8 *msg;
    int step;
    if (!g_ov017_inline_mode) {
        if (g_ov017_inline_cooldown > 0) g_ov017_inline_cooldown--;
        return;
    }
    em = (u8 *)FUN_overlay_17__02120980();
    scr = em ? *(u8 **)(em + 0) : (u8 *)0;
    msg = em ? *(u8 **)(em + 12) : (u8 *)0;
    if (!em || !scr || !msg || FUN_overlay_17__02120c4c(em) == 0) {
        psz_inline_npc_close();
        g_ov017_inline_cooldown = 18;
        return;
    }
    FUN_overlay_17__02120d08(em);
    *(s32 *)(em + 40) = 0; /* disable 2D backlog mode while live in 3D engine */
    if (g_ov017_inline_eat_first > 0) {
        g_ov017_inline_eat_first--;
        *(s32 *)(em + 28) = 0;
        *(s32 *)(em + 32) = 0;
        *(s32 *)(em + 36) = 0;
    }
    if (*(s32 *)(msg + 260) == 0) {
        for (step = 0; step < 32; step++) {
            FUN_overlay_17__02123d94(scr, 1);
            FUN_overlay_17__02123c60(scr);
            if (FUN_overlay_17__02120c4c(em) == 0 || *(s32 *)(msg + 260) != 0) break;
        }
    } else {
        FUN_overlay_17__02123d94(scr, *(s32 *)(em + 36));
        FUN_overlay_17__02123c60(scr);
    }
    FUN_overlay_17__0212193c(msg);
    if (*(s32 *)(msg + 260) == 0) {
        for (step = 0; step < 32; step++) {
            if (FUN_overlay_17__02120c4c(em) == 0 || *(s32 *)(msg + 260) != 0) break;
            FUN_overlay_17__02123d94(scr, 1);
            FUN_overlay_17__02123c60(scr);
        }
    }
    if (FUN_overlay_17__02120c4c(em) == 0) {
        psz_inline_npc_close();
        g_ov017_inline_cooldown = 18;
    }
}

void psz_inline_npc_query(PszFrontendUiState *out) {
    psz_ov017_query_dialog(out);
    out->story_head_x = 0;
    out->story_head_y = 0;
    /* Project the live 3D NPC's head using the live ov004 camera so the speech
     * balloon tracks the actual 3D NPC right where they stand in Dairon City! */
    u8 *s = (u8 *)DAT_02108c74[4];
    if (s && (*(u32 *)(s + 36) & 1u)) {
        u32 cam_idx = *(u32 *)(s + 100);
        if (cam_idx < 9u) {
            u8 *cam = ((u8 **)(s + 64))[cam_idx];
            if (cam) {
                float ex = (float)*(s32 *)(cam + 24);
                float ey = (float)*(s32 *)(cam + 28);
                float ez = (float)*(s32 *)(cam + 32);
                float tx = (float)*(s32 *)(cam + 36);
                float ty = (float)*(s32 *)(cam + 40);
                float tz = (float)*(s32 *)(cam + 44);
                float ux = (float)*(s32 *)(cam + 48);
                float uy = (float)*(s32 *)(cam + 52);
                float uz = (float)*(s32 *)(cam + 56);
                float fx = tx - ex, fy = ty - ey, fz = tz - ez;
                float fl = __builtin_sqrtf(fx * fx + fy * fy + fz * fz);
                if (fl > 1.0f) {
                    fx /= fl; fy /= fl; fz /= fl;
                    float rx = fy * uz - fz * uy;
                    float ry = fz * ux - fx * uz;
                    float rz = fx * uy - fy * ux;
                    float rl = __builtin_sqrtf(rx * rx + ry * ry + rz * rz);
                    if (rl > 1e-4f) {
                        rx /= rl; ry /= rl; rz /= rl;
                        float cux = ry * fz - rz * fy;
                        float cuy = rz * fx - rx * fz;
                        float cuz = rx * fy - ry * fx;
                        float dx = (float)g_ov017_inline_npc_pos[0] - ex;
                        float dy = (float)(g_ov017_inline_npc_pos[1] + 7400) - ey;
                        float dz = (float)g_ov017_inline_npc_pos[2] - ez;
                        float vx = dx * rx + dy * ry + dz * rz;
                        float vy = dx * cux + dy * cuy + dz * cuz;
                        float vz = dx * fx + dy * fy + dz * fz;
                        if (vz > 512.0f) {
                            const float tan_half_fov_y = 0.41421356f;
                            float denom = vz * tan_half_fov_y;
                            int hx = (int)((vx / denom) * 1000.0f);
                            int hy = (int)((vy / denom) * 1000.0f);
                            if (hx < -2500) hx = -2500;
                            if (hx >  2500) hx =  2500;
                            if (hy < -900)  hy = -900;
                            if (hy >  900)  hy =  900;
                            out->story_head_x = hx + 10000;
                            out->story_head_y = hy;
                        }
                    }
                }
            }
        }
    }
}

/* Override 0x020775cc: Dairon City walk-up NPC interactable callback.
 * Keeps physical 3D town NPC conversations (Ohyo, Plaza/Guild/Sewer residents,
 * Info Desk, Gray) live inside the 60 FPS 3D engine (ov004) with an in-world
 * speech balloon instead of unloading the city into the 2D visual novel. */
void FUN_020775cc(char *s) {
    typedef struct { s32 x, y, z; } V;
    if (FUN_02077664(s)) {
        u64 next = DAT_0211c844[1] * DAT_0211c844[0] + DAT_0211c844[2];
        DAT_0211c844[0] = next;
        next = (next >> 32) * 5u;
        V pos = *(V *)(s + 28);
        *(s32 *)(s + 76) = 15;
        *(s32 *)(s + 80) = 6;
        *(s32 *)(s + 84) = UNK_020f2880[(u32)(next >> 32)];
        *(V *)(s + 88) = pos;
        FUN_020a1218(*(s8 *)(*(char **)(s + 4) + 18));
    } else if (!*(s32 *)(s + 100)) {
        s32 ev_id = **(s32 **)(s + 68);
        if (ev_id >= 0 && ev_id != 20) {
            psz_inline_npc_open(ev_id, (const s32 *)(s + 28));
            return;
        }
        *(s32 *)(s + 100) = FUN_02033430(DAT_02108c68, 5, 1, ev_id);
    }
}
