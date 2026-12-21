/* Native macOS port implementations for ov004 HUD Menus:
 *  - HUD[ 1]: Start Menu (Status pages, Menu navigation, Submenus, Enter/Update/Exit)
 *  - HUD[ 8]: Quest Info
 *  - HUD[ 9]: Quest Abandon / Result
 *  - HUD[11]: Techniques
 *  - HUD[12]: Save Menu
 *  - HUD[13]: Quit to Title
 *  - HUD[15]: Info Message Box
 *  - HUD[16]: Quest Stage Message Box
 *  - HUD[18]: Personal Event Menu
 */
typedef unsigned char  u8;
typedef signed char    s8;
typedef unsigned short u16;
typedef signed short   s16;
typedef unsigned int   u32;
typedef signed int     s32;

extern u8 g_ov004_mem[];
extern u8 g_arm9_mem[];

#define OV4_PTR(addr)  (g_ov004_mem + ((u32)(addr) - 0x0211e640u))
#define OV4_U32(addr)  (*(u32 *)OV4_PTR(addr))
#define OV4_S32(addr)  (*(s32 *)OV4_PTR(addr))
#define OV4_PV(addr)   (*(void **)OV4_PTR(addr))

extern void *DAT_02108d04;
extern void *DAT_02108c64;
extern void *DAT_02108c68;
extern u8    DAT_0211a210[];
extern u8    DAT_0211a3b8[];
extern u8    DAT_0211a3c4[];
extern u8    DAT_0211a51c[];
extern u32   DAT_020fa284;
extern u32   DAT_020fa288;
extern u32   DAT_0211a3bc;
extern void *DAT_0211a1f4;

extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern int   FUN_020bbf6c(u32);
extern int   FUN_020bbf94(u32);
extern int   FUN_020bbfa8(u32);
extern void  FUN_0203d010(void *);
extern void *FUN_020c2b50(void *);
extern void  FUN_020c2b68(void *);
extern void  FUN_020c2b84(void *, const void *, int, int, int);
extern void  FUN_020c2bfc(void *, const void *, int, int, int);
extern void  FUN_020c2c4c(void *);
extern int   FUN_020c2c80(void *);
extern void  FUN_020c2c8c(void *);
extern void  FUN_020c2d94(int, int, int);
extern int   FUN_020c2e38(void);
extern void *FUN_020c1fc8(void);
extern int   FUN_020c2438(void *, const void *, const void *, int);
extern int   FUN_020c247c(void *, const void *, int);
extern int   FUN_020c2608(void *, int);
extern void  FUN_020c2624(void *, void *);
extern void  FUN_020c193c(int, int, int, int, int);
extern void *FUN_020c3564(void *);
extern void  FUN_0206557c(u32, void *, s32);

/* Captured UTF-8/ASCII text for Single-Screen native Message Pack / Info Dialog UI (HUD[15] & HUD[16], #83) */
char g_psz_hud_msg_text[256];

static void hud_capture_msg_text(const void *raw) {
    const u8 *s = (const u8 *)raw;
    int oi = 0;
    if (!s) { g_psz_hud_msg_text[0] = '\0'; return; }
    while (*s && oi < 254) {
        u8 c = *s++;
        if (c == '\r') continue;
        if (c == '\n') {
            g_psz_hud_msg_text[oi++] = '\n';
        } else if (c >= 0x20u && c <= 0x7eu) {
            g_psz_hud_msg_text[oi++] = (char)c;
        } else if (c == 0x81u && *s) {
            /* Common Shift-JIS punctuation -> clean ASCII */
            u8 c2 = *s++;
            if (c2 == 0x40u) g_psz_hud_msg_text[oi++] = ' ';
            else if (c2 == 0x42u) g_psz_hud_msg_text[oi++] = '.';
            else if (c2 == 0x41u || c2 == 0x43u) g_psz_hud_msg_text[oi++] = ',';
            else if (c2 == 0x46u) g_psz_hud_msg_text[oi++] = ':';
            else if (c2 == 0x48u) g_psz_hud_msg_text[oi++] = '?';
            else if (c2 == 0x49u) g_psz_hud_msg_text[oi++] = '!';
            else if (c2 == 0x5bu || c2 == 0x5cu || c2 == 0x7cu) g_psz_hud_msg_text[oi++] = '-';
            else if (c2 == 0x66u || c2 == 0x67u) g_psz_hud_msg_text[oi++] = '\'';
            else if (c2 == 0x68u || c2 == 0x69u) g_psz_hud_msg_text[oi++] = '"';
            else if (c2 == 0x69u || c2 == 0x6au) g_psz_hud_msg_text[oi++] = '(';
            else if (c2 == 0x6bu) g_psz_hud_msg_text[oi++] = ')';
        } else if (c == 0x82u && *s) {
            u8 c2 = *s++;
            if (c2 >= 0x4fu && c2 <= 0x58u) g_psz_hud_msg_text[oi++] = (char)('0' + (c2 - 0x4fu));
            else if (c2 >= 0x60u && c2 <= 0x79u) g_psz_hud_msg_text[oi++] = (char)('A' + (c2 - 0x60u));
            else if (c2 >= 0x81u && c2 <= 0x9au) g_psz_hud_msg_text[oi++] = (char)('a' + (c2 - 0x81u));
        } else if (c >= 0x80u && *s) {
            s++; /* skip unknown 2-byte Shift-JIS */
        }
    }
    while (oi > 0 && (g_psz_hud_msg_text[oi - 1] == ' ' || g_psz_hud_msg_text[oi - 1] == '\n')) oi--;
    g_psz_hud_msg_text[oi] = '\0';
}
extern void  FUN_020c3578(void *);
extern void  FUN_020c35ac(void *, int);
extern void  FUN_020c35d4(void *, const void *);
extern void  FUN_020c3788(void *, const void *, int, int, int);
extern void  FUN_020c38f0(void *, int);
extern void  FUN_020c32b4(const void *, int);
extern void  FUN_020c331c(int, int, int, int);
extern void  FUN_020c3f90(void *, int, const void *, const void *);
extern void  FUN_02071d0c(void *);
extern void *FUN_02072af0(void);
extern int   FUN_02072c20(void *, int, int);
extern void *FUN_02077930(void);
extern int   FUN_02077d98(void *);
extern int   FUN_02077da8(void *);
extern void  FUN_02077dd4(void *);
extern void *FUN_02077e08(void *);
extern void  FUN_02077e34(void *, int, int, int);
extern int   FUN_02077e48(void *);
extern int   FUN_02077e58(void *);
extern int   FUN_02077e68(void *);
extern void  FUN_02077e78(void *);
extern void  FUN_02077e84(void *);
extern void *FUN_02077f3c(void);
extern int   FUN_02077fec(void *);
extern int   FUN_02078038(void *);
extern int   FUN_0207890c(void);
extern void *FUN_02079114(void);
extern void  FUN_02079160(void *, const s32 *, int, int, int, int, int, int, int);
extern int   FUN_02084be4(void *);
extern int   FUN_02084bf8(void *);
extern int   FUN_02084c1c(void *);
extern int   FUN_02084cc8(void *);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern int   FUN_02087138(void *);
extern void  FUN_0208971c(void *, const void *);
extern void *FUN_0208bce4(void);
extern void  FUN_0208bcf0(void);
extern void  FUN_0208bd14(void *);
extern void  FUN_0208bdb8(void);
extern void *FUN_0208f068(void);
extern void *FUN_0208efa8(void *, int, int, int);
extern void  FUN_0209e2b4(void *);
extern int   FUN_0209e2e8(void *);
extern void *FUN_020b07b0(void *);
extern void *FUN_020b0828(void *);
extern void  FUN_02039534(void *, void *);
extern int   FUN_020b5b64(void *, void *, int);
extern int   FUN_020b5c58(void *);
extern int   FUN_020b5c64(void *, void *, int);
extern int   FUN_020b5d44(void *);
extern int   FUN_020b5d54(void *, void *, int);
extern int   FUN_020b5e48(void *);
extern int   FUN_020b5e54(void *, void *, int);
extern int   FUN_020b5f50(void *);
extern int   FUN_020b5f5c(void *, void *, int);
extern int   FUN_020b6028(void *);
extern int   FUN_020b6c68(void *, void *, int);
extern int   FUN_0206e98c(void *, void *);
extern void *FUN_02031a74(void);
extern void *FUN_02032134(void *);
extern void *FUN_02032164(void *);
extern void *FUN_02032194(void *);
extern void  FUN_02033400(void *, int);
extern void *FUN_0205e0c4(void);
extern void *FUN_0205e260(void);
extern void *FUN_0205e464(void);
extern void  FUN_0200c938(void *, int);

/* ov004 HUD status-icon buffer singleton (0x02129920 / 0x02129958 / 0x0212997c) */
void *FUN_overlay_4__02129920(u8 *self) {
    int i;
    FUN_0200c938(self, 0x18);
    FUN_0200c938(self + 0x18, 0x18);
    FUN_0200c938(self + 0x30, 0x18);
    for (i = 0; i < 6; i++) {
        *(u32 *)(self + i * 4) = 0u;
        *(u32 *)(self + 0x18 + i * 4) = 0u;
        *(u32 *)(self + 0x30 + i * 4) = 0u;
    }
    return self;
}

void FUN_02129958(void) {
    if (!OV4_PV(0x02197f24u)) {
        void *p = FUN_020ba894(0x48);
        if (p) p = FUN_overlay_4__02129920((u8 *)p);
        OV4_PV(0x02197f24u) = p;
    }
}

void FUN_overlay_4__02129958(void) { FUN_02129958(); }

void FUN_overlay_4__0212997c(void) {
    void *p = OV4_PV(0x02197f24u);
    if (p) {
        FUN_020ba8ac(p);
        OV4_PV(0x02197f24u) = (void *)0;
    }
}

/* Helper: invoke player vtable[23] (+0x5c) to restore player control after exiting HUD */
static void hud_restore_player(void) {
    if (DAT_02108d04) {
        void (**vt)(void *) = *(void (***)(void *))DAT_02108d04;
        if (vt && vt[23]) vt[23](DAT_02108d04);
    }
}

static void hud_lock_player(int stop_anim) {
    if (DAT_02108d04) {
        *(u32 *)((u8 *)DAT_02108d04 + 0x250) |= 1u;
        if (stop_anim) FUN_0203d010(DAT_02108d04);
    }
}

static void hud_destroy_bg(void **slot) {
    if (*slot) {
        FUN_020c2c4c(*slot);
        FUN_020c2b68(*slot);
        FUN_020ba8ac(*slot);
        *slot = (void *)0;
    }
    /* Clear Sub-BG1 text tilemap so old submenu text tiles never bleed into the next HUD mode */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
}

static void hud_clear_vram_bg(void *bg_holder) {
    if (bg_holder && *(void **)bg_holder) {
        u8 *inner = *(u8 **)bg_holder;
        u32 sz0 = *(u32 *)(inner + 0x50);
        u32 sz1 = *(u32 *)(inner + 0x54);
        FUN_0206557c(0u, FUN_0205e260(), sz0);
        FUN_0206557c(0u, FUN_0205e464(), sz1);
    }
}

static void hud_vcall_dtor(void **slot) {
    if (*slot) {
        void *p = *slot;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        *slot = (void *)0;
    }
}

/* ============================================================================
 * HUD[1]: Start Menu (0x0212058c..0x02121c50)
 * ============================================================================ */
typedef struct {
    u32 id;
    u32 desc;
    u32 flag;
    u16 spr;
    u16 pad;
    void (*cb)(int);
} StartMenuEntry;

void FUN_overlay_4__0212058c(u8 *e) {
    *(u32 *)(e + 0) = 0xffffffffu;
    *(u32 *)(e + 4) = 0u;
    *(u32 *)(e + 8) = 0u;
    *(u16 *)(e + 12) = 0u;
    *(u32 *)(e + 16) = 0u;
}

void FUN_overlay_4__02121974(u8 *dst, const u8 *src) {
    *(u32 *)(dst + 0)  = *(const u32 *)(src + 0);
    *(u32 *)(dst + 4)  = *(const u32 *)(src + 4);
    *(u32 *)(dst + 8)  = *(const u32 *)(src + 8);
    *(u16 *)(dst + 12) = *(const u16 *)(src + 12);
    *(u32 *)(dst + 16) = *(const u32 *)(src + 16);
}

void FUN_overlay_4__021206b8(u8 *self) {
    u32 cfg[8];
    const u32 *p0 = (const u32 *)OV4_PTR(0x0212d620u);
    const u32 *p1 = (const u32 *)OV4_PTR(0x0212d640u);
    int i;
    FUN_020c35ac(self, 1);
    for (i = 0; i < 8; i++) cfg[i] = p0[i];
    FUN_020c35d4(self, cfg);
    FUN_020c38f0(self, 0);
    *(u32 *)(self + 0x3c) = 0u;

    FUN_020c35ac(self + 0x40, 1);
    for (i = 0; i < 8; i++) cfg[i] = p1[i];
    FUN_020c35d4(self + 0x40, cfg);
    FUN_020c38f0(self + 0x40, 0);
    *(u32 *)(self + 0x7c) = 0u;
}

void *FUN_overlay_4__021205a0(u8 *self) {
    int i;
    FUN_020c3564(self);
    *(u32 *)(self + 0x3c) = 0u;
    FUN_020c3564(self + 0x40);
    *(u32 *)(self + 0x7c) = 0u;
    *(s32 *)(self + 0x80) = -1;
    *(s32 *)(self + 0x84) = -1;
    *(s32 *)(self + 0x88) = -1;
    *(s32 *)(self + 0x8c) = 0;
    *(s32 *)(self + 0x90) = 0;
    *(s32 *)(self + 0x94) = 0;
    *(s32 *)(self + 0x98) = 0;
    *(s32 *)(self + 0x9c) = 0;
    *(s32 *)(self + 0xa0) = 0;
    *(s32 *)(self + 0x158) = 0;
    FUN_overlay_4__021206b8(self);
    for (i = 0; i < 9; i++) {
        FUN_overlay_4__0212058c(self + 0xa4 + i * 20);
    }
    *(s32 *)(self + 0x90) = FUN_02077e58(FUN_02077930());
    *(s32 *)(self + 0x94) = FUN_02077e68(FUN_02077930());
    return self;
}

void *FUN_overlay_4__0212063c(u8 *self) {
    FUN_020c2624(FUN_020c1fc8(), self + 0x84);
    FUN_020c2624(FUN_020c1fc8(), self + 0x80);
    FUN_020c3578(self + 0x40);
    FUN_020c3578(self);
    return self;
}

void *FUN_overlay_4__0212066c(void) {
    return OV4_PV(0x02192d4cu);
}

void FUN_overlay_4__02120678(void) {
    void *p = FUN_020ba894(0x15c);
    if (p) p = FUN_overlay_4__021205a0((u8 *)p);
    OV4_PV(0x02192d4cu) = p;
}

void FUN_overlay_4__02120694(void) {
    void *p = OV4_PV(0x02192d4cu);
    if (p) {
        FUN_overlay_4__0212063c((u8 *)p);
        FUN_020ba8ac(p);
        OV4_PV(0x02192d4cu) = (void *)0;
    }
}

int FUN_overlay_4__02121884(void *self) {
    (void)self;
    if (*(s32 *)(DAT_0211a3c4 + 8) < 0) return 0;
    if ((s8)DAT_0211a3c4[12] == 0) return 0;
    if ((*(u16 *)DAT_0211a3b8 & 2u) != 0) return 0;
    return 1;
}

int FUN_overlay_4__02121abc(void *self) {
    (void)self;
    if (FUN_02084bf8(DAT_0211a51c)) {
        if (DAT_02108c64 && (s8)((u8 *)DAT_02108c64)[20] != 0) return 0;
    }
    return 1;
}

void FUN_overlay_4__02121a8c(u8 *self, int next_hud) {
    FUN_02077e34(FUN_02077930(), *(s32 *)(self + 0x88), *(s32 *)(self + 0x90), *(s32 *)(self + 0x94));
    *(s32 *)(self + 0x9c) = next_hud;
    *(s32 *)(self + 0x88) = 11;
}

void FUN_overlay_4__02121628(int id) {
    u8 *sm = (u8 *)OV4_PV(0x02192d4cu);
    if (!sm) return;
    switch (id) {
    case 0:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 5);  break;
    case 1:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 4);  break;
    case 2:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 3);  break;
    case 3:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 6);  break;
    case 4:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 11); break;
    case 5:
        if (FUN_overlay_4__02121884(sm)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            *(s32 *)(sm + 0x94) = 0;
            *(s32 *)(sm + 0x88) = 5;
        } else {
            FUN_020c193c(0, 5, 0, 0, -1);
        }
        break;
    case 8:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 18); break;
    case 9:  FUN_020c193c(0, 0, 0, 0, -1); FUN_overlay_4__02121a8c(sm, 17); break;
    case 10:
        FUN_020c193c(0, 0, 0, 0, -1);
        *(s32 *)(sm + 0x94) = 0;
        *(s32 *)(sm + 0x88) = 9;
        break;
    default: break;
    }
}

extern void  psz_port_request_options(void);

void FUN_overlay_4__02121794(int id) {
    u8 *sm = (u8 *)OV4_PV(0x02192d4cu);
    if (!sm) return;
    if (id == 11) {
        if (FUN_overlay_4__02121abc(sm)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            FUN_overlay_4__02121a8c(sm, 12);
        } else {
            FUN_020c193c(0, 5, 0, 0, -1);
        }
    } else if (id == 12) {
        FUN_020c193c(0, 0, 0, 0, -1);
        FUN_overlay_4__02121a8c(sm, 13);
    } else if (id == 13) {
        FUN_020c193c(0, 0, 0, 0, -1);
        psz_port_request_options();
    }
}

void FUN_overlay_4__02121800(int id) {
    u8 *sm = (u8 *)OV4_PV(0x02192d4cu);
    if (!sm) return;
    if (id == 6) {
        FUN_020c193c(0, 0, 0, 0, -1);
        FUN_overlay_4__02121a8c(sm, 8);
    } else if (id == 7) {
        u8 *pl = (u8 *)DAT_02108d04;
        if (!pl) return;
        if (*(s32 *)(pl + 0xfc) == FUN_02084cc8(DAT_0211a51c)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            FUN_overlay_4__02121a8c(sm, 9);
        } else {
            FUN_020c193c(0, 5, 0, 0, -1);
        }
    }
}

void FUN_overlay_4__021218c4(u8 *self) {
    const u8 *tbl = OV4_PTR(0x0212d6b0u);
    int i;
    *(s32 *)(self + 0x158) = 0;
    for (i = 0; i < 9; i++) {
        const u8 *ent = tbl + i * 20;
        u32 id = *(const u32 *)ent;
        if (id == 8) {
            if (!FUN_02084c1c(DAT_0211a51c) || FUN_02084be4(DAT_0211a51c) != 0) continue;
        } else if (id == 9) {
            if (!FUN_02084c1c(DAT_0211a51c) || FUN_02084be4(DAT_0211a51c) != 1) continue;
        } else if (id == 4) {
            u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
            if (slot && (s8)slot[0x20] == 2) continue; /* CASTs cannot use Techniques */
        }
        {
            s32 n = *(s32 *)(self + 0x158);
            FUN_overlay_4__02121974(self + 0xa4 + n * 20, ent);
            *(s32 *)(self + 0x158) = n + 1;
        }
    }
}

void FUN_overlay_4__0212198c(u8 *self) {
    const u8 *tbl = OV4_PTR(0x0212d660u);
    int i;
    *(s32 *)(self + 0x158) = 2;
    for (i = 0; i < 9; i++) {
        u8 *dst = self + 0xa4 + i * 20;
        if (i < *(s32 *)(self + 0x158)) {
            FUN_overlay_4__02121974(dst, tbl + i * 20);
            if (*(u32 *)dst == 7u && DAT_02108d04) {
                if (*(s32 *)((u8 *)DAT_02108d04 + 0xfc) != FUN_02084cc8(DAT_0211a51c)) {
                    *(u16 *)(dst + 12) = 0x2au;
                }
            }
        } else {
            FUN_overlay_4__0212058c(dst);
        }
    }
}

void FUN_overlay_4__02121a18(u8 *self) {
    const u8 *tbl = OV4_PTR(0x0212d688u);
    int i;
    *(s32 *)(self + 0x158) = 3;
    for (i = 0; i < 9; i++) {
        u8 *dst = self + 0xa4 + i * 20;
        if (i == 0) {
            /* Row 0: Save */
            FUN_overlay_4__02121974(dst, tbl + 0);
            if (*(u32 *)dst == 11u && !FUN_overlay_4__02121abc(self)) {
                *(u16 *)(dst + 12) = 0x2bu;
            }
        } else if (i == 1) {
            /* Row 1: Options directly under Save (#106) */
            FUN_overlay_4__02121974(dst, tbl + 20);
            *(u32 *)dst = 13u;
            *(u16 *)(dst + 12) = 0x27u; /* System gear/label glyph for dual-screen DS view */
        } else if (i == 2) {
            /* Row 2: Quit / Return to Title */
            FUN_overlay_4__02121974(dst, tbl + 20);
        } else {
            FUN_overlay_4__0212058c(dst);
        }
    }
}

void FUN_overlay_4__02121370(u8 *self) {
    u8 draw[16];
    int i;
    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 0x26u;
    *(s32 *)(draw + 8) = 0x25 << 14;
    *(s32 *)(draw + 12) = 0x31 << 14;
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
    *(s32 *)(draw + 12) = 0xe9 << 12;
    for (i = 0; i < *(s32 *)(self + 0x158); i++) {
        u8 *ent = self + 0xa4 + i * 20;
        int ok = 1;
        if (*(u32 *)ent == 5u) ok = FUN_overlay_4__02121884(self);
        *(u16 *)(draw + 0) = (ok == 1) ? *(u16 *)(ent + 12) : 0x22u;
        *(s32 *)(draw + 8) = 0x09 << 12;
        FUN_020c32b4(draw, *(s32 *)(self + 0x80));
        *(s32 *)(draw + 12) += 0x0d << 12;
    }
}

void FUN_overlay_4__021213fc(u8 *self, int header_spr) {
    u8 draw[16];
    int i;
    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = (u16)header_spr;
    *(s32 *)(draw + 8) = 0x2a << 14;
    *(s32 *)(draw + 12) = 0x31 << 14;
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
    *(s32 *)(draw + 12) = 0xf3 << 12;
    for (i = 0; i < *(s32 *)(self + 0x158); i++) {
        u8 *ent = self + 0xa4 + i * 20;
        *(u16 *)(draw + 0) = *(u16 *)(ent + 12);
        *(s32 *)(draw + 8) = 0x09 << 12;
        FUN_020c32b4(draw, *(s32 *)(self + 0x80));
        *(s32 *)(draw + 12) += 0x0d << 12;
    }
}

void FUN_overlay_4__0212146c(u8 *self) {
    void *tm = FUN_0208f068();
    if (!tm) return;
    if ((OV4_U32(0x02192d50u) & 1u) == 0) {
        OV4_S32(0x0212e774u) = FUN_02077d98(FUN_02077930());
        OV4_U32(0x02192d50u) |= 1u;
    }
    s32 cur = (*(s32 *)(self + 0x88) == 2) ? *(s32 *)(self + 0x90) : *(s32 *)(self + 0x94);
    if (*(s32 *)(self + 0x3c) != 0) return;
    *(s32 *)(self + 0x3c) = 1;
    FUN_020c38f0(self, 0);
    {
        u8 *ent = self + 0xa4 + cur * 20;
        int y = (*(u32 *)(ent + 8) == 2u) ? 0 : 6;
        int desc = *(s32 *)(ent + 4);
        if (desc == 5 && FUN_02084c1c(DAT_0211a51c)) desc = 0x26;
        void *txt = FUN_0208efa8(tm, OV4_S32(0x0212e774u), 0, desc);
        FUN_020c3788(self, txt, 0, y, 2);
    }
}

void FUN_overlay_4__02121518(u8 *self) {
    u8 draw[16];
    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 0u;
    *(s32 *)(draw + 8) = 0x05 << 12;
    *(s32 *)(draw + 12) = (0x0d << 12) * (*(s32 *)(self + 0x90)) + (0xe6 << 12);
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
}

void FUN_overlay_4__02121554(u8 *self) {
    u8 draw[16];
    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 0u;
    *(s32 *)(draw + 8) = 0x05 << 12;
    *(s32 *)(draw + 12) = (0x0d << 12) * (*(s32 *)(self + 0x94)) + (0xf1 << 12);
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
}

void FUN_overlay_4__02121590(u8 *self, s32 *cursor) {
    s32 prev = *cursor;
    s32 count = *(s32 *)(self + 0x158);
    if (FUN_020bbf94(0x80u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *cursor += 1;
        if (*cursor >= count) *cursor = 0;
    }
    if (FUN_020bbf94(0x40u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *cursor -= 1;
        if (*cursor < 0) *cursor = count - 1;
    }
    if (prev != *cursor) {
        *(s32 *)(self + 0x3c) = 0;
    }
    if (FUN_020bbf6c(1u)) {
        u8 *ent = self + 0xa4 + (*cursor) * 20;
        int id = *(s32 *)(ent + 0);
        void (*cb)(int) = *(void (**)(int))(ent + 16);
        if (cb) cb(id);
    }
}

void FUN_overlay_4__02120aac(u8 *self) {
    if (FUN_020bbf94(0x100u) && !FUN_020bbfa8(0x200u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x8c) += 1;
        if (*(s32 *)(self + 0x8c) >= 4) *(s32 *)(self + 0x8c) = 0;
    } else if (FUN_020bbf94(0x200u) && !FUN_020bbfa8(0x100u)) {
        FUN_020c193c(0, 2, 0, 0, -1);
        *(s32 *)(self + 0x8c) -= 1;
        if (*(s32 *)(self + 0x8c) < 0) *(s32 *)(self + 0x8c) = 3;
    }
}

void FUN_overlay_4__02120b48(u8 *self) {
    int h = FUN_02077fec(FUN_02077f3c());
    u8 draw[16];
    const u16 *spr_tbl = (const u16 *)OV4_PTR(0x0212d5a4u);
    const u32 *pos_l = (const u32 *)OV4_PTR(0x0212d600u);
    const u32 *pos_r = (const u32 *)OV4_PTR(0x0212d610u);
    int idx;
    FUN_02071d0c(draw);

    idx = FUN_020bbfa8(0x200u) ? 1 : 0;
    *(u16 *)(draw + 0) = spr_tbl[6 + idx];
    FUN_0208971c(draw + 8, &pos_l[idx * 2]);
    FUN_020c32b4(draw, h);

    idx = FUN_020bbfa8(0x100u) ? 1 : 0;
    *(u16 *)(draw + 0) = spr_tbl[4 + idx];
    FUN_0208971c(draw + 8, &pos_r[idx * 2]);
    FUN_020c32b4(draw, h);

    {
        void *num = FUN_02079114();
        s32 xy[2];
        xy[0] = 0xa1 << 12; xy[1] = 0x115000;
        FUN_02079160(num, xy, 0, 1, *(s32 *)(self + 0x8c) + 1, -1, -1, 8, 0);
        xy[0] = 0xb1 << 12; xy[1] = 0x115000;
        FUN_02079160(num, xy, 0, 1, 4, -1, -1, 8, 0);
    }
    *(u16 *)(draw + 0) = 10u;
    *(s32 *)(draw + 8) = 0xa9 << 12;
    *(s32 *)(draw + 12) = 0x115000;
    FUN_020c32b4(draw, h);
}

void FUN_overlay_4__02120c6c(u8 *self) {
    void *num = FUN_02079114();
    u8 draw[16];
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    s32 xy[2];
    if (!slot) return;
    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = 3u;
    *(s32 *)(draw + 8) = 0x19 << 14;
    *(s32 *)(draw + 12) = 0x49 << 14;
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
    xy[0] = 0x79 << 12; xy[1] = *(s32 *)(draw + 12);
    if (num) FUN_02079160(num, xy, 2, 3, (int)slot[0x56], -1, -1, 8, 0);

    *(u16 *)(draw + 0) = 7u;
    *(s32 *)(draw + 12) += 0x03 << 14;
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
    if (*(s32 *)(self + 0x7c) == 0) {
        FUN_0209e2b4(slot);
        void *tm = FUN_0208f068();
        if (tm) {
            int lang = FUN_02077da8(FUN_02077930());
            int cls = FUN_0209e2e8(slot);
            void *txt = FUN_0208efa8(tm, lang, 1, cls);
            FUN_020c3788(self + 0x40, txt, 0x50, 0, 2);
            *(s32 *)(self + 0x7c) = 1;
        }
    }

    *(u16 *)(draw + 0) = 4u;
    *(s32 *)(draw + 12) += 0x03 << 14;
    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
    {
        s32 exp_val = *(s32 *)(slot + 0x2c);
        xy[0] = 0xb7 << 12; xy[1] = *(s32 *)(draw + 12);
        if (num) FUN_02079160(num, xy, 0, 8, exp_val, FUN_02078038(FUN_02077f3c()), 8, 8, 0);
        *(s32 *)(draw + 12) += 0x03 << 14;
        if (slot[0x56] < 100) {
            *(u16 *)(draw + 0) = 5u;
            FUN_020c32b4(draw, *(s32 *)(self + 0x80));
            xy[1] = *(s32 *)(draw + 12);
            if (num) FUN_02079160(num, xy, 0, 8, *(s32 *)(slot + 0x30) - exp_val, FUN_02078038(FUN_02077f3c()), 8, 8, 0);
        }
        *(u16 *)(draw + 0) = 8u;
        *(s32 *)(draw + 12) += 0x03 << 14;
        FUN_020c32b4(draw, *(s32 *)(self + 0x80));
        xy[1] = *(s32 *)(draw + 12);
        if (num) FUN_02079160(num, xy, 0, 8, *(s32 *)(slot + 0x34), FUN_02078038(FUN_02077f3c()), 8, 8, 0);
    }
}

void FUN_overlay_4__02120e1c(u8 *self) {
    void *num = FUN_02079114();
    u8 draw[16];
    const u16 *icons = (const u16 *)OV4_PTR(0x0212d5ecu);
    u8 *pl = (u8 *)DAT_02108d04;
    if (!pl) return;
    FUN_02071d0c(draw);
    {
        u8 eq_a[16], eq_b[16];
        s32 vals[5], base_vals[5];
        int h = FUN_02078038(FUN_02077f3c());
        int i;
        FUN_02039534(eq_a, FUN_020b07b0(FUN_02086e3c()));
        FUN_02039534(eq_b, FUN_020b0828(FUN_02086e3c()));
        vals[0] = FUN_020b5b64(pl + 0x20, eq_a, -1);
        vals[1] = FUN_020b5e54(pl + 0x20, eq_b, -1);
        vals[2] = FUN_020b5c64(pl + 0x20, eq_a, -1);
        vals[3] = FUN_020b5f5c(pl + 0x20, eq_b, -1);
        vals[4] = FUN_020b5d54(pl + 0x20, eq_a, -1);
        base_vals[0] = FUN_020b5c58(pl + 0x20);
        base_vals[1] = FUN_020b5f50(pl + 0x20);
        base_vals[2] = FUN_020b5d44(pl + 0x20);
        base_vals[3] = FUN_020b6028(pl + 0x20);
        base_vals[4] = FUN_020b5e48(pl + 0x20);
        *(s32 *)(draw + 12) = 0x49 << 14;
        for (i = 0; i < 5; i++) {
            s32 xy[2];
            *(u16 *)(draw + 0) = icons[i];
            *(s32 *)(draw + 8) = 0x19 << 14;
            FUN_020c32b4(draw, *(s32 *)(self + 0x80));
            *(u16 *)(draw + 0) = 3u;
            *(s32 *)(draw + 8) = 0xc7 << 12;
            FUN_020c32b4(draw, h);
            *(u16 *)(draw + 0) = 4u;
            *(s32 *)(draw + 8) = 0xef << 12;
            FUN_020c32b4(draw, h);
            xy[0] = 0xa7 << 12; xy[1] = *(s32 *)(draw + 12);
            if (num) FUN_02079160(num, xy, 2, 4, vals[i], -1, -1, 8, 0);
            xy[0] = 0xcf << 12;
            if (num) FUN_02079160(num, xy, 2, 4, base_vals[i], -1, -1, 8, 0);
            *(s32 *)(draw + 12) += 0x03 << 14;
        }
    }
}

void FUN_overlay_4__02120fb4(u8 *self) {
    void *num = FUN_02079114();
    u8 draw[16];
    const u16 *icons = (const u16 *)OV4_PTR(0x0212d5f6u);
    if (!FUN_02087138(FUN_02086e3c())) return;
    if (!DAT_02108d04) return;
    FUN_02071d0c(draw);
    {
        u8 eq_b[16];
        u8 *pl = (u8 *)DAT_02108d04;
        int i;
        FUN_02039534(eq_b, FUN_020b0828(FUN_02086e3c()));
        *(s32 *)(draw + 12) = 0x49 << 14;
        for (i = 0; i < 5; i++) {
            s32 xy[2];
            *(u16 *)(draw + 0) = icons[i];
            *(s32 *)(draw + 8) = 0x19 << 14;
            FUN_020c32b4(draw, *(s32 *)(self + 0x80));
            *(u16 *)(draw + 0) = 2u;
            *(s32 *)(draw + 8) = 0xef << 12;
            FUN_020c32b4(draw, FUN_02078038(FUN_02077f3c()));
            xy[0] = 0xdf << 12; xy[1] = *(s32 *)(draw + 12);
            if (num) FUN_02079160(num, xy, 2, 2, FUN_020b6c68(pl + 0x20, eq_b, i + 1), -1, -1, 8, 0);
            *(s32 *)(draw + 12) += 0x03 << 14;
        }
    }
}

void FUN_overlay_4__0212108c(u8 *self) {
    u8 draw[16];
    void *num = FUN_02079114();
    if (!FUN_02087138(FUN_02086e3c())) return;
    FUN_02071d0c(draw);
    {
        u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
        int mat_cap = 0;
        int mat_sum = 0;
        int i;
        s32 xy[2];
        if (DAT_0211a1f4) {
            u8 info[16];
            if (FUN_0206e98c(info, DAT_0211a1f4) == 1) mat_cap = (int)(s8)info[5];
        }
        for (i = 0; i < 8; i++) mat_sum += (int)slot[0x4e + i];
        *(s32 *)(draw + 12) = 0x49 << 14;
        *(s32 *)(draw + 8) = 0x19 << 14;
        *(u16 *)(draw + 0) = 6u;
        FUN_020c32b4(draw, *(s32 *)(self + 0x80));
        xy[0] = 0xbd << 12; xy[1] = *(s32 *)(draw + 12);
        if (num) FUN_02079160(num, xy, 2, 3, mat_sum, -1, -1, 8, 0);
        *(s32 *)(draw + 8) = 0xd5 << 12;
        *(u16 *)(draw + 0) = 5u;
        FUN_020c32b4(draw, FUN_02078038(FUN_02077f3c()));
        xy[0] = 0xdd << 12;
        if (num) FUN_02079160(num, xy, 2, 3, mat_cap, -1, -1, 8, 0);

        {
            static const u16 l_spr[4] = { 0x18, 0x13, 0x15, 0x16 };
            static const u16 r_spr[3] = { 0x19, 0x14, 0x17 };
            for (i = 0; i < 4; i++) {
                *(s32 *)(draw + 12) += 0x03 << 14;
                xy[1] = *(s32 *)(draw + 12);
                *(s32 *)(draw + 8) = 0x19 << 14;
                *(u16 *)(draw + 0) = l_spr[i];
                FUN_020c32b4(draw, *(s32 *)(self + 0x80));
                xy[0] = 0x22 << 14;
                if (num) FUN_02079160(num, xy, 2, 3, (int)slot[0x4e + i * 2], -1, -1, 8, 0);
                if (i < 3) {
                    *(s32 *)(draw + 8) = 0xb9 << 12;
                    *(u16 *)(draw + 0) = r_spr[i];
                    FUN_020c32b4(draw, *(s32 *)(self + 0x80));
                    xy[0] = 0xdd << 12;
                    if (num) FUN_02079160(num, xy, 2, 3, (int)slot[0x4f + i * 2], -1, -1, 8, 0);
                }
            }
        }
    }
}

void FUN_overlay_4__02120800(u8 *self) {
    s32 prev_st = *(s32 *)(self + 0x88);
    switch (prev_st) {
    case -1:
        if (*(s32 *)(self + 0x84) != -1 && FUN_020c2608(FUN_020c1fc8(), *(s32 *)(self + 0x84))) {
            int sub = FUN_02077e48(FUN_02077930());
            if (sub == 6) {
                if (FUN_overlay_4__02121884(self)) {
                    *(s32 *)(self + 0x88) = 5;
                } else {
                    *(s32 *)(self + 0x88) = 0;
                    *(s32 *)(self + 0x90) = 0;
                    *(s32 *)(self + 0x94) = 0;
                }
            } else if (sub == 10) {
                *(s32 *)(self + 0x88) = 9;
            } else {
                *(s32 *)(self + 0x88) = 0;
            }
            FUN_02077e34(FUN_02077930(), 0, 0, 0);
            FUN_020c2d94(2, 1, 0);
            FUN_020c193c(0, 4, 0, 0, -1);
        }
        break;
    case 0:
        *(s32 *)(self + 0xa0) = 0;
        if (!FUN_020c2e38()) {
            FUN_overlay_4__021218c4(self);
            *(s32 *)(self + 0x88) = 2;
        }
        break;
    case 2:
        FUN_overlay_4__02121590(self, (s32 *)(self + 0x90));
        FUN_overlay_4__02121370(self);
        FUN_overlay_4__02121518(self);
        FUN_overlay_4__0212146c(self);
        break;
    case 3:
        *(s32 *)(self + 0x94) = 0;
        *(s32 *)(self + 0x88) = 4;
        break;
    case 4:
        FUN_overlay_4__02121590(self, (s32 *)(self + 0x94));
        FUN_overlay_4__021213fc(self, 0x27);
        FUN_overlay_4__02121554(self);
        FUN_overlay_4__0212146c(self);
        break;
    case 5:
        *(s32 *)(self + 0x88) = 6;
        *(s32 *)(self + 0xa0) = 1;
        FUN_overlay_4__0212198c(self);
        FUN_overlay_4__0212146c(self);
        break;
    case 6:
        FUN_overlay_4__02121590(self, (s32 *)(self + 0x94));
        FUN_overlay_4__021213fc(self, 0x28);
        FUN_overlay_4__02121554(self);
        FUN_overlay_4__0212146c(self);
        break;
    case 9:
        *(s32 *)(self + 0x88) = 10;
        *(s32 *)(self + 0xa0) = 1;
        FUN_overlay_4__02121a18(self);
        FUN_overlay_4__0212146c(self);
        break;
    case 10:
        FUN_overlay_4__02121590(self, (s32 *)(self + 0x94));
        FUN_overlay_4__021213fc(self, 0x27);
        FUN_overlay_4__02121554(self);
        FUN_overlay_4__0212146c(self);
        break;
    case 11:
        FUN_020c2d94(2, 2, 0);
        *(s32 *)(self + 0x88) = 12;
        if (!FUN_020c2e38()) {
            FUN_02072c20(FUN_02072af0(), *(s32 *)(self + 0x9c), 0);
        }
        break;
    case 12:
        if (!FUN_020c2e38()) {
            FUN_02072c20(FUN_02072af0(), *(s32 *)(self + 0x9c), 0);
        }
        break;
    default:
        break;
    }

    if (*(s32 *)(self + 0xa0) == 0) {
        FUN_020c331c(0, 0, 0x0d << 16, *(s32 *)(self + 0x84));
    }
    if (prev_st != *(s32 *)(self + 0x88)) {
        *(s32 *)(self + 0x3c) = 0;
    }
    {
        s32 cur_st = *(s32 *)(self + 0x88);
        if (cur_st > 0 && cur_st < 11) {
            if (FUN_020bbf6c(2u)) {
                if (cur_st == 4 || cur_st == 6 || cur_st == 10) {
                    FUN_020c193c(0, 4, 0, 0, -1);
                    *(s32 *)(self + 0x88) = 0;
                }
                if (*(s32 *)(self + 0x88) == 2) {
                    FUN_020c193c(0, 1, 0, 0, -1);
                    FUN_overlay_4__02121a8c(self, 0);
                    FUN_02077e34(FUN_02077930(), 0, 0, 0);
                }
            }
            if (FUN_020bbf6c(8u)) {
                FUN_overlay_4__02121a8c(self, 0);
                FUN_020c193c(0, 4, 0, 0, -1);
                FUN_02077e34(FUN_02077930(), 0, 0, 0);
            }
        }
    }
}

void FUN_overlay_4__02120724(u8 *self) {
    if (*(s32 *)(self + 0x80) != -1 && *(s32 *)(self + 0x84) == -1) {
        *(s32 *)(self + 0x84) = FUN_020c2438(FUN_020c1fc8(), OV4_PTR(0x0212e778u), OV4_PTR(0x0212e794u), 2);
    }
    if (*(s32 *)(self + 0x80) == -1) {
        *(s32 *)(self + 0x80) = FUN_020c2438(FUN_020c1fc8(), OV4_PTR(0x0212e7a8u), OV4_PTR(0x0212e7c0u), 2);
    }
    FUN_overlay_4__02120800(self);
    if (*(s32 *)(self + 0x88) == -1) return;
    FUN_overlay_4__02120aac(self);
    FUN_overlay_4__02120b48(self);
    switch (*(s32 *)(self + 0x8c)) {
    case 0: FUN_overlay_4__02120c6c(self); break;
    case 1: FUN_overlay_4__02120e1c(self); break;
    case 2: FUN_overlay_4__02120fb4(self); break;
    case 3: FUN_overlay_4__0212108c(self); break;
    default: break;
    }
    if (*(s32 *)(self + 0x8c) != 0 && *(s32 *)(self + 0x7c) != 0) {
        *(s32 *)(self + 0x7c) = 0;
        FUN_020c38f0(self + 0x40, 0);
    }
}

void FUN_overlay_4__02121b68(u32 a, u32 b, u32 c, u32 d) {
    volatile u16 *reg = (volatile u16 *)0x0400100eu;
    u16 cur = *reg & 0x43u;
    *reg = (u16)(cur | (a << 14) | (b << 7) | (c << 8) | (d << 2));
}

void FUN_overlay_4__02121af0(void) {
    OV4_U32(0x02192d58u) = 0u;
    hud_lock_player(1);
    FUN_overlay_4__02121b68(0, 1, 16, 5);
    /* Clear stale Sub-BG1 tilemap entries from HUD[0] (e.g. Party/Target text windows)
     * before Start Menu allocates overlapping tile indices (1..54, 81..140, 186..207). */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800u);
    if (!OV4_PV(0x02192d54u)) {
        void *p = FUN_020ba894(4);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02192d54u) = p;
    }
    if (OV4_PV(0x02192d54u)) {
        FUN_020c2c4c(OV4_PV(0x02192d54u));
        FUN_020c2b84(OV4_PV(0x02192d54u), OV4_PTR(0x0212e7d4u), 7, 3, 5);
        OV4_U32(0x02192d58u) = 0u;
    }
}

void FUN_overlay_4__02121b8c(void) {
    hud_lock_player(1);
    if (OV4_U32(0x02192d58u) == 0u) {
        if (FUN_020c2c80(OV4_PV(0x02192d54u))) {
            OV4_U32(0x02192d58u) = 1u;
            FUN_overlay_4__02120678();
            FUN_0208bcf0();
        } else {
            if (FUN_020bbf6c(8u)) {
                FUN_02072c20(FUN_02072af0(), 0, 1);
            }
            return;
        }
    }
    {
        void *sm = FUN_overlay_4__0212066c();
        if (sm) FUN_overlay_4__02120724((u8 *)sm);
    }
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
}

void FUN_overlay_4__02121c04(void) {
    OV4_U32(0x02192d58u) = 0u;
    hud_destroy_bg((void **)OV4_PTR(0x02192d54u));
    FUN_overlay_4__02121b68(0, 1, 16, 5);
    FUN_0208bdb8();
    FUN_overlay_4__02120694();
    hud_restore_player();
}

/* ============================================================================
 * HUD[8]: Quest Info (0x02127ad8..0x0212808e)
 * ============================================================================ */
void FUN_overlay_4__0212806c(void *self, void *tb, const void *cfg) {
    (void)self;
    if (!tb) return;
    FUN_020c35ac(tb, 1);
    FUN_020c35d4(tb, cfg);
    FUN_020c38f0(tb, 0);
}

void *FUN_overlay_4__02127e88(u32 *self) {
    self[0] = 0; self[1] = 0; self[2] = 0; self[3] = 0; self[4] = 0;
    FUN_020c193c(0, 4, 0, 0, -1);
    return self;
}

void *FUN_overlay_4__02127eb0(void) {
    if (!OV4_PV(0x02197f04u)) {
        void *p = FUN_020ba894(0x14);
        if (p) p = FUN_overlay_4__02127e88((u32 *)p);
        OV4_PV(0x02197f04u) = p;
    }
    return OV4_PV(0x02197f04u);
}

void FUN_overlay_4__02127ed8(u32 *self) {
    void *p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[0] = (u32)(unsigned long)p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[1] = (u32)(unsigned long)p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[2] = (u32)(unsigned long)p;
    FUN_overlay_4__0212806c(self, (void *)(unsigned long)self[0], OV4_PTR(0x0212deccu));
    FUN_overlay_4__0212806c(self, (void *)(unsigned long)self[1], OV4_PTR(0x0212deecu));
    FUN_overlay_4__0212806c(self, (void *)(unsigned long)self[2], OV4_PTR(0x0212df0cu));
    self[4] |= 7u;
    self[3] = 0u;
}

void FUN_overlay_4__02127f7c(u32 *self) {
    if (self[4] & 1u) FUN_020c38f0((void *)(unsigned long)self[0], 0);
    if (self[4] & 2u) FUN_020c38f0((void *)(unsigned long)self[1], 0);
    if (self[4] & 4u) FUN_020c38f0((void *)(unsigned long)self[2], 0);
    {
        void *p;
        p = (void *)(unsigned long)self[0]; hud_vcall_dtor(&p); self[0] = 0;
        p = (void *)(unsigned long)self[1]; hud_vcall_dtor(&p); self[1] = 0;
        p = (void *)(unsigned long)self[2]; hud_vcall_dtor(&p); self[2] = 0;
    }
    if (OV4_PV(0x02197f04u)) {
        FUN_020ba8ac(OV4_PV(0x02197f04u));
        OV4_PV(0x02197f04u) = (void *)0;
    }
}

void FUN_overlay_4__02128000(u32 *self) {
    if (self[3] != 0u) return;
    void *qm = FUN_02031a74();
    if (!qm) return;
    void *s0 = FUN_02032134(qm);
    void *s1 = FUN_02032194(qm);
    void *s2 = FUN_02032164(qm);
    if (s0) FUN_020c3788((void *)(unsigned long)self[0], s0, 0, 0, 2);
    if (s1) FUN_020c3788((void *)(unsigned long)self[1], s1, 0, 0, 2);
    if (s2) FUN_020c3788((void *)(unsigned long)self[2], s2, 0, 0, 2);
    self[3] = 1u;
}

void FUN_overlay_4__02127ad8(void) {
    hud_lock_player(0);
    OV4_U32(0x02197eecu) = 0u;
    if (!OV4_PV(0x02197ee8u)) {
        void *p = FUN_020ba894(4);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02197ee8u) = p;
    }
    FUN_020c2c4c(OV4_PV(0x02197ee8u));
    FUN_020c2bfc(OV4_PV(0x02197ee8u), OV4_PTR(0x0212e9e0u), 7, 3, 5);
}

void FUN_overlay_4__02127b34(void) {
    if (OV4_U32(0x02197eecu) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197ee8u))) return;
        OV4_U32(0x02197eecu) = 1u;
        FUN_0208bcf0();
        FUN_overlay_4__02127ed8((u32 *)FUN_overlay_4__02127eb0());
        FUN_020c2d94(2, 1, 0);
        return;
    }
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
    FUN_overlay_4__02128000((u32 *)FUN_overlay_4__02127eb0());
    if (FUN_020c2e38()) return;
    if (FUN_020bbf6c(8u)) {
        FUN_020c193c(0, 4, 0, 0, -1);
        FUN_02077e34(FUN_02077930(), 0, 0, 0);
        FUN_02072c20(FUN_02072af0(), 0, 1);
    }
    if (FUN_020bbf6c(2u)) {
        FUN_020c193c(0, 1, 0, 0, -1);
        FUN_02072c20(FUN_02072af0(), 1, 1);
    }
}

void FUN_overlay_4__02127be8(void) {
    FUN_0208bdb8();
    FUN_overlay_4__02127f7c((u32 *)FUN_overlay_4__02127eb0());
    hud_destroy_bg((void **)OV4_PTR(0x02197ee8u));
    hud_restore_player();
}

/* ============================================================================
 * HUD[9]: Quest Abandon / Result (0x02127c34..0x02127d50, 0x02129520..0x0212991e)
 * ============================================================================ */
extern void FUN_overlay_4__02129814(void *);

void *FUN_overlay_4__02129520(u32 *self) {
    self[0] = 0; self[1] = 0; self[2] = 0xffffffffu;
    self[3] = 0; self[4] = 0; self[5] = 0; self[6] = 0;
    FUN_020c193c(0, 4, 0, 0, -1);
    return self;
}

void *FUN_overlay_4__0212954c(void) {
    if (!OV4_PV(0x02197f20u)) {
        void *p = FUN_020ba894(0x1c);
        if (p) p = FUN_overlay_4__02129520((u32 *)p);
        OV4_PV(0x02197f20u) = p;
    }
    return OV4_PV(0x02197f20u);
}

void FUN_overlay_4__02129574(u32 *self) {
    void *p;
    self[2] = (u32)FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212eadcu), 2);
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[0] = (u32)(unsigned long)p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[1] = (u32)(unsigned long)p;
    FUN_overlay_4__02129814(self);
    self[6] = 0u;
}

void FUN_overlay_4__021295b8(u32 *self) {
    void *p;
    FUN_020c2624(FUN_020c1fc8(), &self[2]);
    p = (void *)(unsigned long)self[0]; hud_vcall_dtor(&p); self[0] = 0;
    p = (void *)(unsigned long)self[1]; hud_vcall_dtor(&p); self[1] = 0;
    if (OV4_PV(0x02197f20u)) {
        FUN_020ba8ac(OV4_PV(0x02197f20u));
        OV4_PV(0x02197f20u) = (void *)0;
    }
}

void FUN_overlay_4__021297c0(void *self, s32 *cursor) {
    (void)self;
    if (FUN_020bbf6c(0x80u)) {
        if (*cursor == 0) {
            *cursor = 1;
            FUN_020c193c(0, 2, 0, 0, -1);
        }
    } else if (FUN_020bbf6c(0x40u)) {
        if (*cursor != 0) {
            *cursor = 0;
            FUN_020c193c(0, 2, 0, 0, -1);
        }
    }
}

void FUN_overlay_4__02129874(u32 *self, int mode) {
    void *tm = FUN_0208f068();
    if (!tm) return;
    int lang = FUN_02077d98(FUN_02077930());
    if (mode == 1) {
        FUN_020c3788((void *)(unsigned long)self[0], FUN_0208efa8(tm, lang, 0, 0x17), 0, 0, 2);
        FUN_020c3788((void *)(unsigned long)self[1], FUN_0208efa8(tm, lang, 0, 0x0e), 0x32, 0, 2);
        FUN_020c3788((void *)(unsigned long)self[1], FUN_0208efa8(tm, lang, 0, 0x0f), 0x32, 0x0d, 2);
    } else if (mode == 2) {
        if (self[3] == 0u) {
            FUN_020c38f0((void *)(unsigned long)self[0], 0);
            FUN_020c3788((void *)(unsigned long)self[0], FUN_0208efa8(tm, lang, 0, 0x18), 0, 0, 2);
            FUN_020c38f0((void *)(unsigned long)self[1], 0);
        }
    }
}

void FUN_overlay_4__02129608(u32 *self) {
    if (self[6] == 0u) {
        if (FUN_020c2e38()) return;
        self[6] = 1u;
        FUN_overlay_4__02129874(self, 1);
    } else if (self[6] == 1u) {
        u8 draw[16];
        *(u16 *)(draw + 0) = 1u;
        *(u16 *)(draw + 2) = 0u;
        *(u16 *)(draw + 4) = 0u;
        FUN_overlay_4__021297c0(self, (s32 *)&self[3]);
        *(s32 *)(draw + 8) = 0x03 << 16;
        *(s32 *)(draw + 12) = (s32)((13u * self[3] + 0x135u) << 12);
        FUN_020c32b4(draw, (int)self[2]);
        if (FUN_020bbf6c(1u)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            if (self[3] == 1u) {
                FUN_02072c20(FUN_02072af0(), 1, 1);
            } else {
                FUN_02077e34(FUN_02077930(), 0, 0, 0);
                if (FUN_0207890c() == 1 && DAT_02108c68) {
                    FUN_02033400(DAT_02108c68, 7);
                }
            }
            self[6] = 2u;
            FUN_02077e34(FUN_02077930(), 0, 0, 0);
            FUN_02072c20(FUN_02072af0(), 0, 1);
            return;
        }
        if (FUN_020bbf6c(8u)) {
            FUN_020c193c(0, 4, 0, 0, -1);
            FUN_02077e34(FUN_02077930(), 0, 0, 0);
            FUN_02072c20(FUN_02072af0(), 0, 1);
        }
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0, 1, 0, 0, -1);
            FUN_02072c20(FUN_02072af0(), 1, 1);
        }
    } else if (self[6] == 2u) {
        if (FUN_020bbf6c(1u)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            FUN_02077e34(FUN_02077930(), 0, 0, 0);
            FUN_02072c20(FUN_02072af0(), 0, 1);
        }
        if (FUN_020bbf6c(8u) || FUN_020bbf6c(2u)) {
            FUN_020c193c(0, 4, 0, 0, -1);
            FUN_02077e34(FUN_02077930(), 0, 0, 0);
            FUN_02072c20(FUN_02072af0(), 0, 1);
        }
    }
}

void FUN_overlay_4__02127c34(void) {
    hud_lock_player(0);
    OV4_U32(0x02197ef4u) = 0u;
    if (!OV4_PV(0x02197ef0u)) {
        void *p = FUN_020ba894(4);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02197ef0u) = p;
    }
    FUN_020c2c4c(OV4_PV(0x02197ef0u));
    FUN_020c2bfc(OV4_PV(0x02197ef0u), OV4_PTR(0x0212e9f8u), 7, 3, 5);
}

void FUN_overlay_4__02127c90(void) {
    if (OV4_U32(0x02197ef4u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197ef0u))) return;
        OV4_U32(0x02197ef4u) = 1u;
        FUN_overlay_4__02129574((u32 *)FUN_overlay_4__0212954c());
        FUN_0208bcf0();
        FUN_020c2d94(2, 1, 0);
        return;
    }
    FUN_overlay_4__02129608((u32 *)FUN_overlay_4__0212954c());
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
}

void FUN_overlay_4__02127cdc(void) {
    FUN_overlay_4__021295b8((u32 *)FUN_overlay_4__0212954c());
    FUN_0208bdb8();
    hud_clear_vram_bg(OV4_PV(0x02197ef0u));
    hud_destroy_bg((void **)OV4_PTR(0x02197ef0u));
    hud_restore_player();
}

/* ============================================================================
 * HUD[11]: Techniques (Enter in src/ov004; Update/Exit + singletons + states 3/4)
 * ============================================================================ */
extern void *FUN_overlay_4__02128090(void *);
extern void  FUN_overlay_4__0212811c(void *);
extern void  FUN_overlay_4__0212826c(void *, int);
extern void  FUN_overlay_4__02128288(void *);
extern void  FUN_overlay_4__02128584(void *, s32 *, int);
extern void  FUN_overlay_4__021285e8(void *);
extern void  FUN_overlay_4__02128620(void *);
extern void  FUN_overlay_4__0212864c(void *, int, void *, int, int);
extern void  FUN_overlay_4__02128690(void *, void *);

void *FUN_overlay_4__02128160(void) {
    return OV4_PV(0x02197f08u);
}

void FUN_overlay_4__0212816c(void) {
    if (!OV4_PV(0x02197f08u)) {
        void *p = FUN_020ba894(0x28);
        if (p) p = FUN_overlay_4__02128090(p);
        OV4_PV(0x02197f08u) = p;
    }
}

void FUN_overlay_4__02128190(void) {
    void *p = OV4_PV(0x02197f08u);
    if (p) {
        FUN_overlay_4__0212811c(p);
        FUN_020ba8ac(p);
        OV4_PV(0x02197f08u) = (void *)0;
    }
}

void FUN_overlay_4__021281b4(void *self) {
    FUN_overlay_4__02128288(self);
    if (FUN_020bbf6c(8u)) {
        FUN_020c193c(0, 4, 0, 0, -1);
        FUN_02077e34(FUN_02077930(), 0, 0, 0);
        FUN_02072c20(FUN_02072af0(), 0, 1);
    }
}

void FUN_overlay_4__02128458(u8 *self) {
    u8 *tbl = OV4_PTR(0x0212dfb4u);
    FUN_020c331c(4, 0x1a << 12, 0xf3 << 12, *(s32 *)(self + 0x24));
    FUN_overlay_4__0212864c(self, 1, tbl, 2, 0x1a << 12);
    FUN_overlay_4__021285e8(self);
    FUN_overlay_4__02128620(self);
    FUN_overlay_4__02128584(self, (s32 *)(self + 0x14), 2);
    FUN_overlay_4__02128690(self, tbl + (*(s32 *)(self + 0x14)) * 20);
    if (FUN_020bbf6c(2u)) {
        FUN_020c193c(0, 0, 0, 0, -1);
        FUN_overlay_4__0212826c(self, 1);
    }
}

void FUN_overlay_4__021284d4(u8 *self) {
    const u32 *counts = (const u32 *)OV4_PTR(0x0212df50u);
    void **ptrs = (void **)OV4_PTR(0x0212ea2cu);
    int cls = 0;
    if (FUN_02087138(FUN_02086e3c())) {
        u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
        if (slot) cls = (int)(s8)slot[0x22];
    }
    if (cls < 0 || cls > 2) cls = 0;
    {
        u8 *tbl = (u8 *)ptrs[cls];
        int cnt = (int)counts[cls];
        FUN_020c331c(5, 0x1a << 12, 0xf3 << 12, *(s32 *)(self + 0x24));
        FUN_overlay_4__0212864c(self, 1, tbl, cnt, 0x1a << 12);
        FUN_overlay_4__021285e8(self);
        FUN_overlay_4__02128620(self);
        FUN_overlay_4__02128584(self, (s32 *)(self + 0x14), cnt);
        FUN_overlay_4__02128690(self, tbl + (*(s32 *)(self + 0x14)) * 20);
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0, 0, 0, 0, -1);
            FUN_overlay_4__0212826c(self, 1);
        }
    }
}

void FUN_overlay_4__021289b8(void) {
    if (OV4_U32(0x02197f10u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197f0cu))) return;
        FUN_overlay_4__0212816c();
        FUN_0208bcf0();
        FUN_020c2d94(2, 1, 0);
        OV4_U32(0x02197f10u) = 1u;
    }
    {
        void *t = FUN_overlay_4__02128160();
        if (t) FUN_overlay_4__021281b4(t);
    }
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
}

void FUN_overlay_4__02128a00(void) {
    FUN_overlay_4__02128190();
    FUN_0208bdb8();
    if (FUN_020c2c80(OV4_PV(0x02197f0cu))) {
        hud_clear_vram_bg(OV4_PV(0x02197f0cu));
    }
    hud_destroy_bg((void **)OV4_PTR(0x02197f0cu));
    hud_restore_player();
}

/* ============================================================================
 * HUD[12]: Save Menu (Enter in src/ov004; Update/Exit + singletons + state 0)
 * ============================================================================ */
extern void FUN_overlay_4__02128c74(void *);
extern void FUN_overlay_4__02128d04(void *);

void FUN_overlay_4__02128be0(u32 *self) {
    if (self[0]) {
        FUN_020c35ac((void *)(unsigned long)self[0], 1);
        FUN_020c35d4((void *)(unsigned long)self[0], OV4_PTR(0x0212e180u));
        FUN_020c38f0((void *)(unsigned long)self[0], 0);
    }
    if (self[1]) {
        FUN_020c35ac((void *)(unsigned long)self[1], 1);
        FUN_020c35d4((void *)(unsigned long)self[1], OV4_PTR(0x0212e1a0u));
        FUN_020c38f0((void *)(unsigned long)self[1], 0);
    }
    if (self[2]) {
        FUN_020c35ac((void *)(unsigned long)self[2], 1);
        FUN_020c35d4((void *)(unsigned long)self[2], OV4_PTR(0x0212e160u));
        FUN_020c38f0((void *)(unsigned long)self[2], 0);
    }
}

void *FUN_overlay_4__02128a80(u32 *self) {
    void *p;
    self[0] = 0; self[1] = 0; self[2] = 0; self[3] = 0; self[4] = 0;
    self[5] = 0xffffffffu;
    self[6] = 0; self[7] = 0; self[8] = 0;
    self[9] = 0;
    self[5] = (u32)FUN_020c247c(FUN_020c1fc8(), OV4_PTR(0x0212eaacu), 2);
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[0] = (u32)(unsigned long)p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[1] = (u32)(unsigned long)p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[2] = (u32)(unsigned long)p;
    FUN_overlay_4__02128be0(self);
    FUN_overlay_4__02128c74(self);
    FUN_020c193c(0, 4, 0, 0, -1);
    return self;
}

void *FUN_overlay_4__02128b2c(u32 *self) {
    void *p;
    FUN_020c2624(FUN_020c1fc8(), &self[5]);
    p = (void *)(unsigned long)self[0]; hud_vcall_dtor(&p); self[0] = 0;
    p = (void *)(unsigned long)self[1]; hud_vcall_dtor(&p); self[1] = 0;
    p = (void *)(unsigned long)self[2]; hud_vcall_dtor(&p); self[2] = 0;
    return self;
}

void FUN_overlay_4__02128b90(void) {
    if (!OV4_PV(0x02197f14u)) {
        void *p = FUN_020ba894(0x28);
        if (p) p = FUN_overlay_4__02128a80((u32 *)p);
        OV4_PV(0x02197f14u) = p;
    }
}

void *FUN_overlay_4__02128b78(void) {
    if (!OV4_PV(0x02197f14u)) FUN_overlay_4__02128b90();
    return OV4_PV(0x02197f14u);
}

void FUN_overlay_4__02128bb4(void) {
    FUN_02077e84(FUN_02077930());
    void *p = OV4_PV(0x02197f14u);
    if (p) {
        FUN_overlay_4__02128b2c((u32 *)p);
        FUN_020ba8ac(p);
        OV4_PV(0x02197f14u) = (void *)0;
    }
}

void FUN_overlay_4__02128d40(u32 *self) {
    void *tm = FUN_0208f068();
    if (!tm) return;
    int lang = FUN_02077d98(FUN_02077930());
    self[6] = 0u;
    FUN_020c3788((void *)(unsigned long)self[1], FUN_0208efa8(tm, lang, 0, 0x10), 0, 0, 2);
    FUN_020c3788((void *)(unsigned long)self[2], FUN_0208efa8(tm, lang, 0, 0x0e), 0x6e, 0, 2);
    FUN_020c3788((void *)(unsigned long)self[2], FUN_0208efa8(tm, lang, 0, 0x0f), 0x6e, 0x0c, 2);
    self[4] = 1u;
}

void FUN_overlay_4__02129468(void) {
    if (OV4_U32(0x02197f18u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197f1cu))) return;
        OV4_U32(0x02197f18u) = 1u;
        FUN_020c2d94(2, 1, 0);
        FUN_overlay_4__02128b90();
        FUN_0208bcf0();
    }
    FUN_overlay_4__02128d04(FUN_overlay_4__02128b78());
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
}

void FUN_overlay_4__021294ac(void) {
    FUN_overlay_4__02128bb4();
    FUN_0208bdb8();
    hud_clear_vram_bg(OV4_PV(0x02197f1cu));
    hud_destroy_bg((void **)OV4_PTR(0x02197f1cu));
    hud_restore_player();
}

/* ============================================================================
 * HUD[13]: Quit to Title (0x0212aa68..0x0212af1c)
 * ============================================================================ */
extern void FUN_overlay_4__0212ac78(void *);
extern void FUN_overlay_4__0212ad3c(void *);

void *FUN_overlay_4__0212aba0(u32 *self) {
    void *p;
    self[0] = 0; self[1] = 0; self[2] = 0xffffffffu;
    self[3] = 0; self[4] = 0; self[5] = 0;
    self[6] = 1; self[7] = 0; self[8] = 0;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[3] = (u32)(unsigned long)p;
    p = FUN_020ba894(0x3c); if (p) p = FUN_020c3564(p); self[4] = (u32)(unsigned long)p;
    FUN_020c193c(0, 4, 0, 0, -1);
    return self;
}

void FUN_overlay_4__0212ac1c(u32 *self) {
    self[2] = (u32)FUN_020c2438(FUN_020c1fc8(), OV4_PTR(0x0212ebc0u), OV4_PTR(0x0212ebd8u), 2);
    FUN_overlay_4__0212ac78(self);
}

void FUN_overlay_4__0212ac40(u32 *self) {
    void *p;
    p = (void *)(unsigned long)self[3]; hud_vcall_dtor(&p); self[3] = 0;
    p = (void *)(unsigned long)self[4]; hud_vcall_dtor(&p); self[4] = 0;
    FUN_020c2624(FUN_020c1fc8(), &self[2]);
}

void FUN_overlay_4__0212ae80(u32 *self) {
    void *tm = FUN_0208f068();
    if (!tm) return;
    int lang = FUN_02077d98(FUN_02077930());
    int msg_id = ((s8)DAT_0211a210[4] == 3) ? 0x1d : 0x1c;
    FUN_020c3788((void *)(unsigned long)self[3], FUN_0208efa8(tm, lang, 0, msg_id), 0, 0, 2);
    FUN_020c3788((void *)(unsigned long)self[4], FUN_0208efa8(tm, lang, 0, 0x0e), 0x32, 0, 2);
    FUN_020c3788((void *)(unsigned long)self[4], FUN_0208efa8(tm, lang, 0, 0x0f), 0x32, 0x0d, 2);
}

void FUN_overlay_4__0212ad0c(u32 *self) {
    if (!FUN_020c1fc8()) return;
    if (!FUN_020c2608(FUN_020c1fc8(), (int)self[2])) return;
    if (FUN_020c2e38()) return;
    FUN_overlay_4__0212ae80(self);
    self[1] = 0u;
    self[0] = 1u;
}

void FUN_overlay_4__0212adec(void *self) { (void)self; }

void FUN_overlay_4__0212ace0(u32 *self) {
    switch (self[0]) {
    case 0: FUN_overlay_4__0212ad0c(self); break;
    case 1: FUN_overlay_4__0212ad3c(self); break;
    case 2: FUN_overlay_4__0212adec(self); break;
    default: break;
    }
}

void FUN_overlay_4__0212aa68(void) {
    FUN_02077e78(FUN_02077930());
    hud_lock_player(0);
    if (!OV4_PV(0x02197f34u)) {
        void *p = FUN_020ba894(0x24);
        if (p) p = FUN_overlay_4__0212aba0((u32 *)p);
        OV4_PV(0x02197f34u) = p;
    }
    OV4_U32(0x02197f38u) = 0u;
    if (!OV4_PV(0x02197f30u)) {
        void *p = FUN_020ba894(4);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02197f30u) = p;
    }
    if (OV4_PV(0x02197f30u)) {
        FUN_020c2c4c(OV4_PV(0x02197f30u));
        FUN_020c2b84(OV4_PV(0x02197f30u), OV4_PTR(0x0212eba8u), 7, 3, 5);
    }
}

void FUN_overlay_4__0212aaec(void) {
    if (OV4_U32(0x02197f38u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197f30u))) return;
        FUN_overlay_4__0212ac1c((u32 *)OV4_PV(0x02197f34u));
        OV4_U32(0x02197f38u) = 1u;
        FUN_0208bcf0();
        FUN_020c2d94(2, 1, 0);
    }
    FUN_overlay_4__0212ace0((u32 *)OV4_PV(0x02197f34u));
    {
        void *m = FUN_0208bce4();
        if (m) FUN_0208bd14(m);
    }
}

void FUN_overlay_4__0212ab38(void) {
    if (OV4_PV(0x02197f34u)) {
        FUN_overlay_4__0212ac40((u32 *)OV4_PV(0x02197f34u));
        FUN_020ba8ac(OV4_PV(0x02197f34u));
        OV4_PV(0x02197f34u) = (void *)0;
    }
    FUN_0208bdb8();
    hud_destroy_bg((void **)OV4_PTR(0x02197f30u));
    hud_restore_player();
    FUN_02077e84(FUN_02077930());
}

/* ============================================================================
 * HUD[15]: Info Message Box (0x0212c138..0x0212c2ca)
 * ============================================================================ */
void FUN_overlay_4__0212c138(void) {
    hud_lock_player(1);
    g_psz_hud_msg_text[0] = '\0';
    /* Clear stale Sub-screen BG0/BG1 text & tile VRAM before loading bgs_msg so Dual-Screen
     * never bleeds garbled text/tiles behind Message Packs like LMA Report 04 (#83). */
    FUN_0206557c(0u, (void *)0x06200000u, 0x10000);
    OV4_U32(0x02197f58u) = 0u;
    if (!OV4_PV(0x02197f5cu)) {
        void *p = FUN_020ba894(4);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02197f5cu) = p;
    }
    FUN_020c2c4c(OV4_PV(0x02197f5cu));
    FUN_020c2bfc(OV4_PV(0x02197f5cu), OV4_PTR(0x0212ec1cu), 7, 3, 5);
    if (!OV4_PV(0x02197f50u)) {
        void *p = FUN_020ba894(0x3c);
        if (p) p = FUN_020c3564(p);
        OV4_PV(0x02197f50u) = p;
    }
    OV4_U32(0x02197f54u) = 0u;
    FUN_020c193c(0, 4, 0, 0, -1);
}

void FUN_overlay_4__0212c224(void) {
    if (OV4_U32(0x02197f58u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197f5cu))) return;
        void *tb = OV4_PV(0x02197f50u);
        if (tb) {
            FUN_020c35ac(tb, 1);
            FUN_020c35d4(tb, OV4_PTR(0x0212e528u));
            FUN_020c38f0(tb, 0);
            void *msg = FUN_02077e08(FUN_02077930());
            hud_capture_msg_text(msg);
            if (msg) FUN_020c3788(tb, msg, 0, 0, 2);
        }
        OV4_U32(0x02197f58u) = 1u;
        FUN_020c2d94(2, 1, 0);
    }
    if ((s32)OV4_U32(0x02197f54u) < 30) {
        OV4_U32(0x02197f54u) += 1u;
        return;
    }
    if (FUN_020c2e38()) return;
    if (FUN_020bbf6c(1u) || FUN_020bbf6c(2u)) {
        FUN_02077dd4(FUN_02077930());
    }
}

void FUN_overlay_4__0212c1c8(void) {
    g_psz_hud_msg_text[0] = '\0';
    FUN_02077dd4(FUN_02077930());
    hud_vcall_dtor((void **)OV4_PTR(0x02197f50u));
    hud_destroy_bg((void **)OV4_PTR(0x02197f5cu));
    hud_restore_player();
}

/* ============================================================================
 * HUD[16]: Quest Stage Message Box (0x0212c2d4..0x0212c4ee)
 * ============================================================================ */
void FUN_overlay_4__0212c2d4(void) {
    g_psz_hud_msg_text[0] = '\0';
    FUN_0206557c(0u, (void *)0x06200000u, 0x10000);
    if (!OV4_PV(0x02197f60u)) {
        void *p = FUN_020ba894(4);
        if (p) p = FUN_020c2b50(p);
        OV4_PV(0x02197f60u) = p;
    }
    OV4_U32(0x02197f68u) = 0u;
    FUN_020c2c4c(OV4_PV(0x02197f60u));
    FUN_020c2bfc(OV4_PV(0x02197f60u), OV4_PTR(0x0212ec34u), 7, 3, 5);
    if (!OV4_PV(0x02197f6cu)) {
        void *p = FUN_020ba894(0x3c);
        if (p) p = FUN_020c3564(p);
        OV4_PV(0x02197f6cu) = p;
    }
    OV4_U32(0x02197f64u) = 0u;
    hud_lock_player(1);
}

void FUN_overlay_4__0212c3a8(void) {
    if (OV4_U32(0x02197f68u) == 0u) {
        if (!FUN_020c2c80(OV4_PV(0x02197f60u))) return;
        void *tb = OV4_PV(0x02197f6cu);
        if (tb) {
            FUN_020c35ac(tb, 1);
            FUN_020c35d4(tb, OV4_PTR(0x0212e558u));
            FUN_020c38f0(tb, 0);
            void *tm = FUN_0208f068();
            if (tm && DAT_0211a3bc) {
                int lang = FUN_02077d98(FUN_02077930());
                u32 idx = DAT_020fa288;
                const u32 *ids = (const u32 *)OV4_PTR(0x0212e54cu);
                void *fmt = FUN_0208efa8(tm, lang, 4, (int)ids[idx]);
                void *qm = FUN_02031a74();
                if (qm) {
                    char buf[256];
                    void *qname = FUN_02032134(qm);
                    FUN_020c3f90(buf, 256, fmt, qname);
                    hud_capture_msg_text(buf);
                    FUN_020c3788(tb, buf, 0, 0, 2);
                    FUN_020c193c(0, (idx == 2u) ? 6 : 4, 0, 0, -1);
                }
            }
        }
        FUN_020c2d94(2, 1, 0);
        OV4_U32(0x02197f68u) = 1u;
    }
    if ((s32)OV4_U32(0x02197f64u) < 30) {
        OV4_U32(0x02197f64u) += 1u;
        return;
    }
    if (FUN_020bbf6c(2u) || FUN_020bbf6c(1u)) {
        DAT_020fa288 = 0xffffffffu;
        DAT_0211a3bc = 0u;
        DAT_020fa284 = 0xffffffffu;
        FUN_02072c20(FUN_02072af0(), 0, 1);
    }
}

void FUN_overlay_4__0212c354(void) {
    g_psz_hud_msg_text[0] = '\0';
    hud_vcall_dtor((void **)OV4_PTR(0x02197f6cu));
    hud_destroy_bg((void **)OV4_PTR(0x02197f60u));
    hud_restore_player();
}

/* ============================================================================
 * HUD[18]: Personal Event Menu (0x0212c4f0..0x0212c53c)
 * ============================================================================ */
extern void FUN_overlay_4__0212c608(void);
extern void FUN_overlay_4__0212c62c(void);
extern void FUN_overlay_4__0212c6a0(void *);

void FUN_overlay_4__0212c4f0(void) {
    hud_lock_player(0);
    FUN_overlay_4__0212c608();
}

void FUN_overlay_4__0212c510(void) {
    void *p = OV4_PV(0x02197f70u);
    if (p) FUN_overlay_4__0212c6a0(p);
}

void FUN_overlay_4__0212c524(void) {
    FUN_overlay_4__0212c62c();
    hud_restore_player();
}
