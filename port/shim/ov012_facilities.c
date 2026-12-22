/* Native macOS port implementation of missing GameState 8 (ov012) City Facilities
 * (Guild Quest Counter, Shops, Storage Trunk/Bank, Tekker, Photon Collector, etc.).
 * 949/954 functions are already compiled from src/ov012/*.c; this file provides
 * GameState 8 Enter/Update/Exit, facility singleton ctors/dtors, and Ghidra-missed
 * vtable callbacks & tiny helpers.
 */
#include "port_host_api.h"
#include "../host_mac/psz_shop_state.h"

/* ---- External ARM9 helpers ---- */
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern void  FUN_020ba8b4(void *);
extern void *FUN_020ba918(u32);
extern void *FUN_020ba374(const char *, u32 *, int);
extern void *FUN_020ba440(void *);
extern void  FUN_020b9cf4(void *, void *);
extern void  FUN_020b9f68(void *);
extern void  FUN_0200c394(void *, u32, u32, void (*)(void *), void (*)(void *));
extern void  FUN_0200c4d4(void *, u32, u32, void (*)(void *));
extern void  FUN_0200c938(void *, u32);
extern void *FUN_0200d16c(void);
extern void *FUN_02031a74(void);
extern void  FUN_02031ee4(void *);
extern void  FUN_02032018(void *, int);
extern void  FUN_020325cc(void *);
extern void  FUN_02033400(void *, int);
extern int   FUN_0203a1fc(void *);
extern void  FUN_02050db4(void);
extern void *FUN_0205e260(void);
extern void *FUN_0205e464(void);
extern void  FUN_0206557c(u32, void *, s32);
extern void  FUN_02071d0c(void *);
extern void  FUN_02077f48(void);
extern void  FUN_02077f6c(void);
extern int   FUN_02079114(void);
extern void  FUN_02079144(void);
extern void  FUN_02079160(int, const void *, int, int, int, int, int, int, int);
extern int   FUN_02084900(void *);
extern int   FUN_020849d4(void *);
extern void  FUN_02084a1c(void *, int);
extern int   FUN_02084be4(void *);
extern int   FUN_02084be8(void *);
extern int   FUN_02084c1c(void *);
extern void *FUN_02086150(int);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern void *FUN_0208724c(void *);
extern void  FUN_0208971c(void *, const void *);
extern void *FUN_0208efa8(void *, int, int, int);
extern void  FUN_0208efd4(void *, int);
extern void *FUN_0208f068(void);
extern void  FUN_02090ba8(void);
extern void  FUN_02090bd4(void);
extern void *FUN_02090c20(void);
extern void  FUN_020910bc(void *, int, int);
extern void  FUN_0209dfb8(void *);
extern void  FUN_0209e01c(void *);
extern void *FUN_020a0ce8(void);
extern void  FUN_020a45a4(int);
extern int   FUN_020b028c(void *, void *, int);
extern int   FUN_020b0450(void *, u32, int);
extern int   FUN_020b0494(void *);
extern int   FUN_020b04f4(void *, void *);
extern int   FUN_020bbf6c(u32);
extern void  FUN_020c193c(u32, u32, int, u32, int);
extern u32   FUN_020c1a78(u32, int);
extern void *FUN_020c1fc8(void);
extern void  FUN_020c2624(void *, int *);
extern void  FUN_020c2b50(void *);
extern void  FUN_020c2b68(void *);
extern int   FUN_020c2d94(int, int, int);
extern void  FUN_020c32b4(void *, int);
extern void  FUN_020c3788(void *, const void *, int, int, u32);

/* ---- External ov012 functions already in src/ov012/ ---- */
extern int   FUN_overlay_12__021206e0(void *, int);
extern void *FUN_overlay_12__021209d8(void *);
extern void *FUN_overlay_12__021209f4(void *);
extern void *FUN_overlay_12__021209f8(void *);
extern void  FUN_overlay_12__02120d58(void *, void *);
extern void *FUN_overlay_12__0212144c(void);
extern void  FUN_overlay_12__02121508(void);
extern void *FUN_overlay_12__02121524(void *);
extern void  FUN_overlay_12__02121d70(void *, int);
extern void  FUN_overlay_12__02121e84(void);
extern void  FUN_overlay_12__02121ebc(void *, int);
extern void  FUN_overlay_12__0212293c(void);
extern void *FUN_overlay_12__02122978(void *);
extern void  FUN_overlay_12__02122e00(void *, int, int);
extern int   FUN_overlay_12__02122f34(void *, int);
extern int   FUN_overlay_12__02122f60(void *, int);
extern void  FUN_overlay_12__02122fb0(void);
extern void *FUN_overlay_12__0212350c(void *, int);
extern void *FUN_overlay_12__02124e0c(void);
extern void  FUN_overlay_12__021279a8(void *);
extern void *FUN_overlay_12__02127b04(void *);
extern void  FUN_overlay_12__021280a0(void *, int, int);
extern void *FUN_overlay_12__02128228(void *, int);
extern int   FUN_overlay_12__0212947c(void *);
extern void  FUN_overlay_12__021296f0(void *);
extern int   FUN_overlay_12__02129708(void *);
extern int   FUN_overlay_12__021297e8(void *);
extern void *FUN_overlay_12__02129fc4(void);
extern void *FUN_overlay_12__02129fd8(void);
extern int   FUN_overlay_12__02129fe4(void *);
extern void  FUN_overlay_12__0212ad18(void *);
extern void  FUN_overlay_12__0212b19c(void *, int, int, int, void *, void *);
extern int   FUN_overlay_12__0212b4c0(void *, int, int);
extern void  FUN_overlay_12__0212bf68(void *);
extern void  FUN_overlay_12__0212c694(void *);
extern void  FUN_overlay_12__0212c84c(void);
extern void  FUN_overlay_12__02131388(void *);
extern int   FUN_overlay_12__02131ad0(int);
extern void  FUN_overlay_12__02132410(void);
extern void  FUN_overlay_12__02132478(void);
extern void  FUN_overlay_12__02133360(void);
extern void  FUN_overlay_12__021341f0(void);
extern void  FUN_overlay_12__02134868(int);
extern int   FUN_overlay_12__02134874(void);
extern int   FUN_overlay_12__02134888(void);
extern void  FUN_overlay_12__02135160(void);
extern void  FUN_overlay_12__02135168(void *, void *, int, int, void *, int, int, int);
extern void  FUN_overlay_12__021351e0(void *);
extern void *FUN_overlay_12__02135270(void *);
extern void *FUN_overlay_12__021352a8(void *, void *, int);
extern void *FUN_overlay_12__02135454(void);
extern void  FUN_overlay_12__02135464(void);
extern void  FUN_overlay_12__021354f4(void *);
extern void  FUN_overlay_12__021359e4(void *);
extern int   FUN_overlay_12__02135c00(void);
extern void *FUN_overlay_12__02135cac(void);
extern void  FUN_overlay_12__021362a0(void);
extern void  FUN_overlay_12__021362f4(void);
extern void  FUN_overlay_12__02136344(void);
extern void  FUN_overlay_12__02136808(int, void *);
extern void  FUN_overlay_12__021375f8(void *);
extern void  FUN_overlay_12__0212af9c(void);
extern void  FUN_overlay_12__0212afd0(void);
extern void  FUN_overlay_12__0212af68(void);
extern int   FUN_overlay_12__02125fd8(void *);
extern void  FUN_overlay_12__02126728(void *);
extern void  FUN_overlay_12__021268b4(void *, u32);
extern void  FUN_overlay_12__02126c08(void);
extern int   FUN_overlay_12__02126c78(void *);
extern int   FUN_overlay_12__02126cb8(void);
extern int   FUN_overlay_12__02126d68(void *);
extern int   FUN_overlay_12__02126dac(void *);
extern int   FUN_overlay_12__02126df8(void *);
extern int   FUN_overlay_12__02126f38(void *);
extern void  FUN_overlay_12__02127310(void *);
extern void  FUN_overlay_12__02127484(void *, u32);
extern int   FUN_overlay_12__021275b0(void *);
extern void  FUN_overlay_12__02127748(void);
extern int   FUN_overlay_12__021277b0(void *);
extern int   FUN_overlay_12__02127860(void *);
extern int   FUN_overlay_12__021278ac(void *);
extern void  FUN_overlay_12__02129e34(const void *, int);
extern void *FUN_overlay_12__0212aadc(void *);
extern void *FUN_overlay_12__0212bc2c(void *);
extern u32   FUN_overlay_12__0212be3c(void *, int);
extern int   FUN_overlay_12__0212bf0c(void *, int, int);
extern u32   FUN_overlay_12__0212d2e8(void *, int);
extern int   FUN_overlay_12__0212d354(const void *, const void *);
extern int   FUN_overlay_12__02132390(void);
extern u8    g_ov012_mem[];

/* ---- External ARM9 & ov012 data symbols ---- */
extern void *DAT_020f6c3c[];
extern void *DAT_02101dd4;
extern void *DAT_02108c64;
extern void *DAT_02108c68;
extern u32   DAT_0211a3c0;
extern u8    DAT_0211a51c[];
extern u8   *DAT_0211a624;

extern u32   DAT_overlay_12__02138490[];
extern u8    DAT_overlay_12__021387b4[];
extern u8    DAT_overlay_12__0213d37c[];
extern u8    DAT_overlay_12__0213d3d0[];
extern u8    DAT_overlay_12__0213d404[];
extern u8    DAT_overlay_12__0213d558[];
extern u8    DAT_overlay_12__0213dcb4[];
extern u8    DAT_overlay_12__0213dd08[];
extern u8    DAT_overlay_12__0213ddbc[];
extern u8    DAT_overlay_12__0213de38[];
extern u8    DAT_overlay_12__0213df80[];
extern void *DAT_overlay_12__0213ec88;
extern void *DAT_overlay_12__0213ec8c;
extern void *DAT_overlay_12__0213ec90;
extern void *DAT_overlay_12__0213ec94;
extern u8   *DAT_overlay_12__0213ec98;
extern void *DAT_overlay_12__0213ecd4;
extern void *DAT_overlay_12__0213ecd8;
extern void *DAT_overlay_12__0213ed20;
extern u8   *DAT_overlay_12__0213ed24;
extern u8   *DAT_overlay_12__0213ef6c;
extern void *DAT_overlay_12__0213f2b8;
extern u8   *DAT_overlay_12__0213f2c0;
extern u8   *DAT_overlay_12__0213f2c8;
extern u8   *DAT_overlay_12__0213f2d4;
extern u8   *DAT_overlay_12__0213f2dc;
extern u32   DAT_overlay_12__0213f2fc[];
extern u8   *DAT_overlay_12__0213f318;
extern u8   *DAT_overlay_12__0213f324;

/* ============================================================================
 * ARM9 helpers used by ov012 Enter/Exit
 * ============================================================================ */
void FUN_02031eb0(u8 *self, int slot, const char *path) {
    u32 sz = 0;
    if (!self || slot < 0 || slot >= 2) return;
    void *raw = FUN_020ba374(path, &sz, 16);
    *(void **)(self + 20 + slot * 4) = raw;
    *(void **)(self + 12 + slot * 4) = raw ? FUN_020ba440(raw) : (void *)0;
}

void FUN_02031e88(void *self) {
    FUN_02032018(self, 1);
    FUN_02031eb0((u8 *)self, 0, (const char *)DAT_020f6c3c[0]);
    FUN_02031eb0((u8 *)self, 1, (const char *)DAT_020f6c3c[1]);
}

void FUN_02090f38(u8 *self, int mode) {
    (void)FUN_0200d16c();
    if (self && *(s32 *)(self + 8) == -1) {
        FUN_020c1a78(6u, -1);
        FUN_020c1a78(5u, -1);
        *(s32 *)(self + 8) = (mode == 0) ? 14 : 18;
        FUN_020910bc(self, 0, 1);
    }
}

/* ============================================================================
 * Trivial no-ops & tiny constructors / destructors in ov012
 * ============================================================================ */
void FUN_overlay_12__0211eb90(void) {}
void FUN_overlay_12__0211ebd4(void) {}
void FUN_overlay_12__021209e4(void) {}
void FUN_overlay_12__02122e14(void) {}
void FUN_overlay_12__02122f30(void) {}
void FUN_overlay_12__02122ffc(void) {}
void FUN_overlay_12__02126c70(void) {}
void FUN_overlay_12__02126c74(void) {}
void FUN_overlay_12__02128d60(void) {}
void FUN_overlay_12__02128d70(void) {}
int  FUN_overlay_12__0212d088(void) { return 0; }

void FUN_overlay_12__021228bc(u32 *self) {
    if (self) { self[0] = 0xffffffffu; self[1] = 0u; }
}

void FUN_overlay_12__02134a0c(u32 *self) {
    if (self) { self[0] = 0u; self[1] = 0u; }
}

/* ============================================================================
 * DS Protect callback & security check (021336f8 / 02133730 / 021341b4)
 * ============================================================================ */
extern u32 FUN_020c5b1c(u32 cb);

void FUN_overlay_12__021341b4(void) {
    u8 *p = DAT_0211a624;
    if (p) {
        p[118] = (u8)((s32)p[118] >> p[119]);
    }
}

void FUN_overlay_12__021336f8(void) {
    u8 *p = DAT_0211a624;
    if (!p) return;
    FUN_0209dfb8(p);
    p = DAT_0211a624;
    p[119] = (u8)((s32)p[119] >> 2);
    if (p[119] != 0) {
        /* Raw ov012 0x02133720: passes 0x021341b4 to DSProtect_IsFlashcart
         * (FUN_020c5b1c); on genuine DS it returns 0 and never invokes it. */
        FUN_020c5b1c((u32)(unsigned long)FUN_overlay_12__021341b4);
    }
}

void FUN_overlay_12__02133730(void) {
    if (DAT_0211a624) FUN_0209e01c(DAT_0211a624);
}

/* ============================================================================
 * Mode 0: Guild Quest Counter (02120938..021209b4, 021214e4, 02121e48..02121ea0)
 * ============================================================================ */
void *FUN_overlay_12__02120938(u8 *self) {
    FUN_overlay_12__021209d8(self);
    *(void **)(self + 0) = DAT_overlay_12__0213d37c;
    return self;
}

void *FUN_overlay_12__0212094c(u8 *self) {
    FUN_overlay_12__021209f4(self);
    return self;
}

void *FUN_overlay_12__02120958(u8 *self) {
    FUN_overlay_12__021209f4(self);
    FUN_020ba8ac(self);
    return self;
}

void FUN_overlay_12__021214e4(void) {
    if (!DAT_overlay_12__0213ec98) {
        void *p = FUN_020ba918(51u << 6);
        if (p) p = FUN_overlay_12__02121524(p);
        DAT_overlay_12__0213ec98 = (u8 *)p;
    }
}

void FUN_overlay_12__0212096c(void) {
    FUN_overlay_12__021214e4();
}

void FUN_overlay_12__02120974(void) {
    if (DAT_overlay_12__0213ec98) {
        *(u32 *)(DAT_overlay_12__0213ec98 + 0xc9c) = 1u;
    }
}

void *FUN_overlay_12__0212098c(void) {
    if (!DAT_overlay_12__0213ec88) {
        void *p = FUN_020ba894(4u);
        if (p) p = FUN_overlay_12__02120938((u8 *)p);
        DAT_overlay_12__0213ec88 = p;
    }
    return DAT_overlay_12__0213ec88;
}

void FUN_overlay_12__021209b4(void) {
    FUN_overlay_12__02121508();
    if (DAT_overlay_12__0213ec88) {
        void *p = DAT_overlay_12__0213ec88;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        DAT_overlay_12__0213ec88 = (void *)0;
    }
}

void FUN_overlay_12__02121e48(void) {
    if (DAT_overlay_12__0213ec98) {
        FUN_overlay_12__02121d70(DAT_overlay_12__0213ec98, *(s32 *)(DAT_overlay_12__0213ec98 + 0xc94));
    }
    FUN_overlay_12__02121e84();
}

void FUN_overlay_12__02121e68(void) {
    if (DAT_02108c68) FUN_02033400(DAT_02108c68, 7);
    FUN_overlay_12__0212293c();
    FUN_overlay_12__02121e84();
}

void FUN_overlay_12__02121ea0(void) {
    if (DAT_overlay_12__0213ec98) {
        FUN_overlay_12__02121ebc(DAT_overlay_12__0213ec98, *(s32 *)(DAT_overlay_12__0213ec98 + (203 << 4)));
    }
}

/* ============================================================================
 * Modes 1, 2, 3/7/8, 4, 5, 6, 9: Remaining City Facility Singletons & Vtables
 * ============================================================================ */
void FUN_overlay_12__02120aac(u8 *self) {
    void *sub = *(void **)(self + 4);
    if (sub) {
        FUN_overlay_12__021375f8(sub);
        FUN_020ba8ac(sub);
        *(void **)(self + 4) = (void *)0;
    }
    if (DAT_overlay_12__0213ec8c) {
        void *p = DAT_overlay_12__0213ec8c;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        DAT_overlay_12__0213ec8c = (void *)0;
    }
}

void *FUN_overlay_12__02120ae4(void) {
    if (!DAT_overlay_12__0213ec8c) {
        void *p = FUN_020ba894(16u);
        if (p) p = FUN_overlay_12__021209f8(p);
        DAT_overlay_12__0213ec8c = p;
    }
    return DAT_overlay_12__0213ec8c;
}

void *FUN_overlay_12__02120b0c(u8 *self, u32 kind) {
    FUN_overlay_12__021209d8(self);
    *(void **)(self + 0) = DAT_overlay_12__0213d3d0;
    *(u32 *)(self + 4) = 0u;
    *(u32 *)(self + 8) = kind;
    *(u32 *)(self + 12) = 0u;
    *(u32 *)(self + 16) = 0u;
    return self;
}

void *FUN_overlay_12__02120b2c(void *self) {
    FUN_overlay_12__021209f4(self);
    return self;
}

void FUN_overlay_12__02120bc8(u8 *self) {
    void *sub = *(void **)(self + 4);
    if (sub) {
        FUN_overlay_12__021354f4(sub);
        FUN_020ba8ac(sub);
        *(void **)(self + 4) = (void *)0;
    }
    if (DAT_overlay_12__0213ec90) {
        void *p = DAT_overlay_12__0213ec90;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        DAT_overlay_12__0213ec90 = (void *)0;
    }
}

void *FUN_overlay_12__02120c00(u32 kind) {
    if (!DAT_overlay_12__0213ec90) {
        void *p = FUN_020ba894(20u);
        if (p) p = FUN_overlay_12__02120b0c((u8 *)p, kind);
        DAT_overlay_12__0213ec90 = p;
    }
    return DAT_overlay_12__0213ec90;
}

void *FUN_overlay_12__02120c2c(u8 *self) {
    int i;
    FUN_overlay_12__021209d8(self);
    *(void **)(self + 0) = DAT_overlay_12__0213d404;
    FUN_0200c394(self + 4, 2u, 4u, FUN_020c2b50, FUN_020c2b68);
    *(u32 *)(self + 12) = 0u;
    *(u32 *)(self + 16) = 0u;
    *(u32 *)(self + 20) = 0u;
    *(u32 *)(self + 24) = 0u;
    *(s32 *)(self + 28) = -1;
    *(s32 *)(self + 32) = -1;
    *(u32 *)(self + 36) = 0u;
    *(s32 *)(self + 40) = -1;
    FUN_0200c938(self + 44, 16u);
    *(u32 *)(self + 60) = 0u;
    *(u32 *)(self + 64) = 1u;
    *(u32 *)(self + 68) = 0u;
    *(u32 *)(self + 72) = 0u;
    for (i = 0; i < 4; i++) {
        int dis = 0;
        if (i == 2) {
            if (FUN_02084c1c(DAT_0211a51c) != 0) {
                if (FUN_02084be4(DAT_0211a51c) != 0) dis = 1;
            } else {
                if (FUN_02084be8(DAT_0211a51c) != 0) dis = 1;
            }
        }
        *(u32 *)(self + 44 + i * 4) = (u32)dis;
        if (dis) (*(u32 *)(self + 60))++;
    }
    return self;
}

void *FUN_overlay_12__02121424(void) {
    if (!DAT_overlay_12__0213ec94) {
        void *p = FUN_020ba894(76u);
        if (p) p = FUN_overlay_12__02120c2c((u8 *)p);
        DAT_overlay_12__0213ec94 = p;
    }
    return DAT_overlay_12__0213ec94;
}

void FUN_overlay_12__02122a80(u8 *self) {
    u8 *bg = *(u8 **)(self + 4);
    FUN_0206557c(0u, (void *)0x05000000u, 0x200);
    if (bg) {
        FUN_0206557c(0u, FUN_0205e260(), *(s32 *)(bg + 80));
        FUN_0206557c(0u, FUN_0205e464(), *(s32 *)(bg + 84));
    }
    FUN_overlay_12__02135464();
    FUN_overlay_12__02135160();
    FUN_overlay_12__0212c84c();
    if (DAT_overlay_12__0213ecd4) {
        void *p = DAT_overlay_12__0213ecd4;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        DAT_overlay_12__0213ecd4 = (void *)0;
    }
}

void *FUN_overlay_12__02122ae0(void) {
    if (!DAT_overlay_12__0213ecd4) {
        void *p = FUN_020ba894(16u);
        if (p) p = FUN_overlay_12__02122978(p);
        DAT_overlay_12__0213ecd4 = p;
    }
    return DAT_overlay_12__0213ecd4;
}

void *FUN_overlay_12__02122b08(u8 *self) {
    FUN_overlay_12__021209d8(self);
    *(void **)(self + 0) = DAT_overlay_12__0213d558;
    FUN_020c2b50(self + 4);
    *(u32 *)(self + 8) = 0u;
    *(u32 *)(self + 12) = 0u;
    return self;
}

void *FUN_overlay_12__02122b28(u8 *self) {
    FUN_020c2b68(self + 4);
    FUN_overlay_12__021209f4(self);
    return self;
}

void FUN_overlay_12__02122c0c(u8 *self) {
    u8 *bg = *(u8 **)(self + 4);
    FUN_0206557c(0u, (void *)0x05000000u, 0x200);
    if (bg) {
        FUN_0206557c(0u, FUN_0205e260(), *(s32 *)(bg + 80));
        FUN_0206557c(0u, FUN_0205e464(), *(s32 *)(bg + 84));
    }
    FUN_overlay_12__021362a0();
    if (DAT_overlay_12__0213ecd8) {
        void *p = DAT_overlay_12__0213ecd8;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        DAT_overlay_12__0213ecd8 = (void *)0;
    }
}

void *FUN_overlay_12__02122c64(void) {
    if (!DAT_overlay_12__0213ecd8) {
        void *p = FUN_020ba894(16u);
        if (p) p = FUN_overlay_12__02122b08((u8 *)p);
        DAT_overlay_12__0213ecd8 = p;
    }
    return DAT_overlay_12__0213ecd8;
}

/* ============================================================================
 * Mode 4 (Storage Trunk / Bank) & Mode 9 (Gallery/Records) helpers
 * ============================================================================ */
void *FUN_overlay_12__02124fc4(u8 *self) {
    int i;
    *(void **)(self + 0) = DAT_overlay_12__0213dd08;
    void *tm = FUN_0208f068();
    if (tm && *(s32 *)(self + 4) >= 0) {
        FUN_0208efd4(tm, *(s32 *)(self + 4));
        *(s32 *)(self + 4) = -1;
    }
    for (i = 0; i < 2; i++) {
        s32 *hp = (s32 *)(self + 8 + i * 4);
        if (*hp != -1) {
            FUN_020c2624(FUN_020c1fc8(), hp);
            *hp = -1;
        }
    }
    void *child = *(void **)(self + 16);
    if (child) {
        void (**vt)(void *) = *(void (***)(void *))child;
        if (vt && vt[1]) vt[1](child);
        *(void **)(self + 16) = (void *)0;
    }
    FUN_0200c4d4(self + 20, 2u, 4u, FUN_020c2b68);
    return self;
}

void *FUN_overlay_12__02125c00(u8 *self) {
    FUN_overlay_12__02124fc4(self);
    FUN_020ba8ac(self);
    return self;
}

void *FUN_overlay_12__02125178(u8 *self) {
    *(void **)(self + 0) = DAT_overlay_12__0213dcb4;
    void *c = *(void **)(self + 40);
    if (c) {
        void (**vt)(void *) = *(void (***)(void *))c;
        if (vt && vt[1]) vt[1](c);
        *(void **)(self + 40) = (void *)0;
    }
    FUN_overlay_12__02122fb0();
    if (*(void **)(self + 68)) {
        FUN_020ba8b4(*(void **)(self + 68));
        *(void **)(self + 68) = (void *)0;
    }
    if (*(void **)(self + 72)) {
        FUN_020ba8b4(*(void **)(self + 72));
        *(void **)(self + 72) = (void *)0;
    }
    FUN_overlay_12__02124fc4(self);
    return self;
}

void *FUN_overlay_12__021251c4(u8 *self) {
    FUN_overlay_12__02125178(self);
    FUN_020ba8ac(self);
    return self;
}

void *FUN_overlay_12__02125c84(u8 *self) { return *(void **)(self + 16); }
void *FUN_overlay_12__0212630c(u8 *self) { return *(void **)(self + 16); }

void *FUN_overlay_12__02126188(void) {
    if (!DAT_overlay_12__0213ed20) {
        u8 *p = (u8 *)FUN_020ba894(12u);
        if (p) {
            FUN_overlay_12__021209d8(p);
            *(void **)(p + 0) = DAT_overlay_12__0213ddbc;
            *(u32 *)(p + 4) = 0u;
            *(u32 *)(p + 8) = 0u;
        }
        DAT_overlay_12__0213ed20 = p;
    }
    return DAT_overlay_12__0213ed20;
}

void FUN_overlay_12__021261bc(u8 *self) {
    FUN_020a45a4(2);
    *(volatile u16 *)0x0400000au = (u16)((*(volatile u16 *)0x0400000au & 67u) | 4u);
    FUN_020a45a4(8);
    *(volatile u16 *)0x0400000eu = (u16)((*(volatile u16 *)0x0400000eu & 67u) | (25u << 4));
    {
        volatile u32 *dc_b = (volatile u32 *)0x04001000u;
        u32 layers = ((*dc_b >> 8) & 0x1fu) | 8u;
        *dc_b = (*dc_b & 0xffffe0ffu) | (layers << 8);
    }
    *(volatile u16 *)0x0400100eu = (u16)((*(volatile u16 *)0x0400100eu & 67u) | (25u << 4));
    if (!*(void **)(self + 4)) {
        void *p = FUN_020ba894(48u);
        if (p) p = FUN_overlay_12__02127b04(p);
        *(void **)(self + 4) = p;
    }
}

int FUN_overlay_12__021268d0(u32 unused, u32 val) {
    (void)unused;
    u8 *p = DAT_overlay_12__0213ed24;
    if (!p) return 0;
    s32 st = *(s32 *)(p + 4);
    if (st == 2) { *(u32 *)(p + 16) = val; return 1; }
    if (st == 3) { *(u32 *)(p + 20) = val; return 1; }
    return 0;
}

int FUN_overlay_12__021274a0(u32 unused, u32 val) {
    (void)unused;
    u8 *p = DAT_overlay_12__0213ef6c;
    if (!p) return 0;
    *(u32 *)(p + 20) = val;
    return 1;
}

void *FUN_overlay_12__02127b88(u8 *self) {
    *(void **)(self + 0) = DAT_overlay_12__0213de38;
    void *c = *(void **)(self + 16);
    if (c) {
        void (**vt)(void *) = *(void (***)(void *))c;
        if (vt && vt[1]) vt[1](c);
        *(void **)(self + 16) = (void *)0;
    }
    FUN_02079144();
    FUN_overlay_12__021279a8(self + 20);
    return self;
}

void *FUN_overlay_12__02127bb8(u8 *self) {
    FUN_overlay_12__02127b88(self);
    FUN_020ba8ac(self);
    return self;
}

/* ============================================================================
 * Misc ov012 helpers, Meseta Bank & Item Trade helpers
 * ============================================================================ */
void FUN_overlay_12__021231d8(void *self) {
    FUN_overlay_12__02122e00(self, 1, 1);
}

int FUN_overlay_12__02123be0(void *self, int key, int a, int b) {
    int idx = FUN_overlay_12__02122f60(FUN_overlay_12__0212350c(self, a), key);
    int other = b;
    if (idx < 0) {
        idx = FUN_overlay_12__02122f60(FUN_overlay_12__0212350c(self, b), key);
        other = a;
    }
    if (idx < 0) return key;
    return FUN_overlay_12__02122f34(FUN_overlay_12__0212350c(self, other), idx);
}

typedef struct { s32 x, y; } Ov12Pair;
typedef struct { s16 glyph, a, b, pad; Ov12Pair pos; } Ov12Draw;

void FUN_overlay_12__02127f4c(void *unused, void *items, int mode) {
    const Ov12Pair *tbl = (const Ov12Pair *)DAT_overlay_12__02138490;
    Ov12Pair countpos = tbl[3], usedpos = tbl[2], markerpos = tbl[1], modepos, lastpos;
    Ov12Draw marker, modedraw, last;
    int handle = FUN_overlay_12__02131ad0(0);
    int font = FUN_02079114();
    int count = *(s16 *)((u8 *)items + 8);
    int used = FUN_020b0494(items);
    int digits = 2;
    (void)unused;
    if (count >= 100) {
        countpos = tbl[6];
        usedpos = tbl[5];
        markerpos = tbl[4];
        digits = 3;
    }
    FUN_02071d0c(&marker);
    marker.glyph = 10;
    FUN_0208971c(&marker.pos, &markerpos);
    FUN_020c32b4(&marker, handle);
    FUN_02079160(font, &countpos, 0, digits, count, handle, -1, 7, 0);
    FUN_02079160(font, &usedpos, 0, digits, used, handle, -1, 7, 0);
    handle = FUN_overlay_12__02131ad0(2);
    modepos = tbl[0];
    FUN_02071d0c(&modedraw);
    FUN_0208971c(&modedraw.pos, &modepos);
    if (mode == 0) modedraw.glyph = 10;
    else if (mode == 1) modedraw.glyph = 21;
    else if (mode == 2) modedraw.glyph = 22;
    FUN_020c32b4(&modedraw, handle);
    handle = FUN_overlay_12__02131ad0(2);
    lastpos = tbl[7];
    FUN_02071d0c(&last);
    last.glyph = 9;
    FUN_0208971c(&last.pos, &lastpos);
    FUN_020c32b4(&last, handle);
}

void FUN_overlay_12__02128920(void) {
    FUN_overlay_12__02120d58(FUN_overlay_12__0212144c(), DAT_overlay_12__0213df80);
}

void *FUN_overlay_12__02128a1c(u8 *self, int index) {
    return FUN_overlay_12__02128228(*(void **)(self + 4), index);
}

void *FUN_overlay_12__02128d4c(void) {
    return DAT_overlay_12__0213f2c8 ? (void *)(DAT_overlay_12__0213f2c8 + 4) : (void *)0;
}

void FUN_overlay_12__02129538(void *unused, s32 val) {
    (void)unused;
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    if (val >= 99999999) val = 99999999;
    *(s32 *)(slot + 52) = val;
}

void FUN_overlay_12__02129554(void *unused, s32 val) {
    (void)unused;
    u8 *shared = (u8 *)FUN_0208724c(FUN_02086e3c());
    if (val >= 99999999) val = 99999999;
    *(s32 *)(shared + (25 << 6)) = val;
}

void FUN_overlay_12__02129574(void *unused, s32 val) {
    (void)unused;
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    if (val >= 99999999) val = 99999999;
    *(s32 *)(slot + 0xcf4) = val;
}

int FUN_overlay_12__0212948c(u8 *self, s32 delta) {
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    s32 pocket = *(s32 *)(slot + 52);
    s32 bank;
    if (*(s32 *)(self + 8) == 0) {
        u8 *shared = (u8 *)FUN_0208724c(FUN_02086e3c());
        bank = *(s32 *)(shared + (25 << 6));
    } else {
        bank = *(s32 *)(slot + 0xcf4);
    }
    if (*(s32 *)(self + 4) == 0) {
        if (bank + delta > 99999999) return 0;
        if (pocket - delta < 0) return 0;
        FUN_overlay_12__02129538(self, pocket - delta);
        if (*(s32 *)(self + 8) == 0) FUN_overlay_12__02129554(self, bank + delta);
        else FUN_overlay_12__02129574(self, bank + delta);
        *(s32 *)(self + 24) = 1;
        return 1;
    } else {
        if (pocket + delta > 99999999) return 0;
        if (bank - delta < 0) return 0;
        FUN_overlay_12__02129538(self, pocket + delta);
        if (*(s32 *)(self + 8) == 0) FUN_overlay_12__02129554(self, bank - delta);
        else FUN_overlay_12__02129574(self, bank - delta);
        *(s32 *)(self + 24) = 1;
        return 1;
    }
}

int FUN_overlay_12__02129598(s32 delta) {
    if (!DAT_overlay_12__0213f2b8 || delta == 0) return 0;
    return FUN_overlay_12__0212948c((u8 *)DAT_overlay_12__0213f2b8, delta);
}

int FUN_overlay_12__021293d8(u8 *self) {
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    s32 pocket = *(s32 *)(slot + 52);
    s32 bank;
    if (*(s32 *)(self + 8) == 0) {
        u8 *shared = (u8 *)FUN_0208724c(FUN_02086e3c());
        bank = *(s32 *)(shared + (25 << 6));
    } else {
        bank = *(s32 *)(slot + 0xcf4);
    }
    FUN_overlay_12__021280a0(self + 20, bank, pocket);
    s32 st = *(s32 *)(self + 16);
    if (st == 0) {
        if (FUN_overlay_12__02134888()) {
            if (FUN_overlay_12__0212947c(self)) {
                *(s32 *)(self + 16) = 1;
                *(s32 *)(self + 12) = 1;
                FUN_overlay_12__021296f0(self);
                FUN_overlay_12__02133360();
                return 0;
            }
            *(s32 *)(self + 16) = 2;
            return 0;
        }
        return FUN_overlay_12__02129708(self);
    } else if (st == 1) {
        if (FUN_overlay_12__021297e8(self)) {
            *(s32 *)(self + 16) = 2;
        }
        return 0;
    } else if (st == 2) {
        FUN_overlay_12__02134868(1);
        return 0;
    }
    return 0;
}

void FUN_overlay_12__0212bd3c(u8 *self) {
    FUN_overlay_12__0212bf68(self + (17 << 4));
}

void FUN_overlay_12__0212b304(u8 *msg) {
    u8 *p = DAT_overlay_12__0213f2c0;
    if (!p) return;
    if (!FUN_overlay_12__0212b4c0(p, (s8)msg[5], (s8)msg[4])) return;
    s32 st = *(s32 *)(p + 64);
    if (st == 2 || st == 3) {
        FUN_overlay_12__0212bd3c(p);
    }
}

void FUN_overlay_12__0212a3a8(void *unused, void *msg) {
    (void)unused;
    FUN_overlay_12__0212b304((u8 *)msg);
}

void FUN_overlay_12__0212af20(void) {
    if (DAT_overlay_12__0213f2c0) FUN_overlay_12__0212ad18(DAT_overlay_12__0213f2c0);
}

void FUN_overlay_12__0212af68(void) {
    u8 *p = DAT_overlay_12__0213f2c0;
    if (p && *(s32 *)(p + 64) == 3) {
        FUN_overlay_12__0212b19c(p, 22, 3, 1, (void *)FUN_overlay_12__0212af9c, (void *)FUN_overlay_12__0212afd0);
    }
}

void FUN_overlay_12__0212b5d0(void) {
    FUN_overlay_12__0212c694(DAT_overlay_12__021387b4);
}

int FUN_overlay_12__0212c000(u8 *items) {
    void *bag = FUN_overlay_12__02129fc4();
    int i;
    for (i = 0; i < 7; i++) {
        u8 *it = items + i * 20;
        if (FUN_0203a1fc(it) == 0) {
            int ok;
            if (FUN_02084900(it)) {
                int cnt = FUN_020849d4(it);
                ok = FUN_020b0450(bag, *(u32 *)(it + 16), cnt);
            } else {
                ok = FUN_020b0450(bag, *(u32 *)(it + 16), -1);
            }
            if (!ok) return 0;
        }
    }
    {
        u8 *slot = (u8 *)FUN_overlay_12__02129fd8();
        s32 cost = FUN_020849d4(items + 140);
        *(s32 *)(slot + 52) -= cost;
    }
    return 1;
}

int FUN_overlay_12__0212c07c(u8 *items) {
    void *bag = FUN_overlay_12__02129fc4();
    int i;
    for (i = 0; i < 7; i++) {
        u8 *it = items + i * 20;
        if (FUN_0203a1fc(it) == 0) {
            if (!FUN_overlay_12__02129fe4(it)) return 0;
            if (FUN_020b028c(bag, it, 0) == -1) return 0;
        }
    }
    {
        u8 *slot = (u8 *)FUN_overlay_12__02129fd8();
        s32 gain = FUN_020849d4(items + 140);
        s32 cur = *(s32 *)(slot + 52) + gain;
        *(s32 *)(slot + 52) = cur;
        if (cur < 0 || cur > 99999999) return 0;
    }
    return 1;
}

void FUN_overlay_12__021319d8(void) {
    u8 *p = DAT_overlay_12__0213f2d4;
    if (!p) return;
    FUN_overlay_12__02136808(*(s32 *)(p + (118 << 2)), p);
    *(s32 *)(p + (118 << 2)) = -1;
    FUN_overlay_12__02131388(p);
}

int FUN_overlay_12__02132dd8(int arg) {
    u8 *p = DAT_overlay_12__0213f2dc;
    if (!p || !*(void **)(p + 68)) return 0;
    u8 *ent = p + 196 + (*(s32 *)(p + 96)) * 0x0fac + (*(s32 *)(p + 108)) * 40;
    u32 tmp[4];
    tmp[0] = *(u32 *)(ent + 0);
    tmp[1] = *(u32 *)(ent + 4);
    tmp[2] = *(u32 *)(ent + 8);
    tmp[3] = *(u32 *)(ent + 12);
    FUN_02084a1c(tmp, arg);
    {
        int (*cb)(void *, u32, u32) = *(int (**)(void *, u32, u32))(p + 68);
        return cb(tmp, *(u32 *)(ent + 16), *(u32 *)(ent + 20));
    }
}

void FUN_overlay_12__02134fc0(void) {
    u8 *p = (u8 *)FUN_overlay_12__02135454();
    if (!p) return;
    FUN_overlay_12__02136808(*(s32 *)(p + 16), DAT_overlay_12__0213f2dc);
    *(s32 *)(p + 16) = -1;
}

int FUN_overlay_12__02134e90(void *item) {
    u8 *p = (u8 *)FUN_overlay_12__02135454();
    if (!p) return 1;
    u8 *bag = (u8 *)FUN_02086e3c() + 16;
    if (*(s16 *)(bag + 8) > FUN_020b0494(bag)) return 1;
    if (FUN_02084900(item) && FUN_020b04f4(bag, item) != -1) return 1;
    void *msg = FUN_overlay_12__021352a8(p + 12, FUN_overlay_12__02135270(*(void **)(p + 0)), 4);
    FUN_overlay_12__02135168(p + 16, msg, 0, 2, (void *)FUN_overlay_12__02134fc0, 0, 0, 0);
    return 0;
}

void *FUN_overlay_12__02135300(int idx) {
    u8 *p = DAT_overlay_12__0213f318;
    if (!p || *(s32 *)(p + 12) == -1) return (void *)0;
    void *tm = FUN_0208f068();
    if (!tm) return (void *)0;
    return FUN_0208efa8(tm, *(s32 *)(p + 12), 1, idx);
}

void FUN_overlay_12__02135bc4(void) {
    u8 *p = (u8 *)FUN_overlay_12__02135cac();
    if (!p) return;
    if (!FUN_overlay_12__02135c00()) return;
    FUN_overlay_12__021351e0(p + 16);
    FUN_overlay_12__02132410();
    FUN_overlay_12__021359e4(p);
}

void FUN_overlay_12__02135bec(void) {
    u8 *p = (u8 *)FUN_overlay_12__02135cac();
    if (p) FUN_overlay_12__021351e0(p + 16);
}

void FUN_overlay_12__0213611c(void) {
    if (DAT_overlay_12__0213f324) FUN_overlay_12__021351e0(DAT_overlay_12__0213f324 + 12);
}

void FUN_overlay_12__02136160(void) {
    if (DAT_overlay_12__0213f324) {
        FUN_overlay_12__021351e0(DAT_overlay_12__0213f324 + 12);
        FUN_overlay_12__02132478();
    }
}

/* ============================================================================
 * GameState 8 (ov012) Enter / Update / Exit (02134890 / 02134968 / 021349b4)
 * ============================================================================ */
void FUN_overlay_12__02134890(void) {
    psz_host_log_hex((u32)(unsigned long)"[GameState 8: ov012 City Facility] ENTER mode", DAT_0211a3c0, 0u);
    DAT_overlay_12__0213f2fc[2] = 0u;
    DAT_overlay_12__0213f2fc[1] = 1u;
    {
        void *node = FUN_020ba918(32u);
        if (node) FUN_020b9cf4(node, DAT_02101dd4);
        DAT_overlay_12__0213f2fc[0] = (u32)(unsigned long)node;
    }
    {
        u32 mode = DAT_0211a3c0;
        void *fac = (void *)0;
        DAT_overlay_12__0213f2fc[4] = mode;
        if (mode == 0u) fac = FUN_overlay_12__0212098c();
        else if (mode == 1u) fac = FUN_overlay_12__02121424();
        else if (mode == 2u) fac = FUN_overlay_12__02120ae4();
        else if (mode == 3u || mode == 7u || mode == 8u) fac = FUN_overlay_12__02120c00(mode);
        else if (mode == 4u) fac = FUN_overlay_12__02126188();
        else if (mode == 5u) fac = FUN_overlay_12__02122ae0();
        else if (mode == 6u) fac = FUN_overlay_12__02122c64();
        else if (mode == 9u) fac = FUN_overlay_12__02124e0c();
        DAT_overlay_12__0213f2fc[3] = (u32)(unsigned long)fac;
    }
    FUN_02031e88(FUN_02031a74());
    FUN_overlay_12__021336f8();
    FUN_overlay_12__021362f4();
    FUN_02077f48();
    {
        void *fac = (void *)(unsigned long)DAT_overlay_12__0213f2fc[3];
        if (fac) {
            void (**vt)(void *) = *(void (***)(void *))fac;
            if (vt && vt[2]) vt[2](fac);
        }
    }
    FUN_02090ba8();
    FUN_02090f38((u8 *)FUN_02090c20(), (int)DAT_overlay_12__0213f2fc[4]);
}

void FUN_overlay_12__02134968(void) {
    if (DAT_02108c64) FUN_020325cc(DAT_02108c64);
    {
        void *fac = (void *)(unsigned long)DAT_overlay_12__0213f2fc[3];
        if (fac) {
            void (**vt)(void *) = *(void (***)(void *))fac;
            if (vt && vt[3]) vt[3](fac);
        }
    }
    if (FUN_overlay_12__02134874()) {
        if (DAT_overlay_12__0213f2fc[1] != 0u && DAT_overlay_12__0213f2fc[2] == 0u) {
            DAT_overlay_12__0213f2fc[2] = 1u;
            if (DAT_02108c68) FUN_02033400(DAT_02108c68, 14);
            DAT_overlay_12__0213f2fc[1] = 0u;
        }
    }
}

void FUN_overlay_12__021349b4(void) {
    psz_host_log((u32)(unsigned long)"[GameState 8: ov012 City Facility] EXIT");
    FUN_02077f6c();
    FUN_02090bd4();
    FUN_overlay_12__02136344();
    FUN_overlay_12__02133730();
    FUN_overlay_12__021341f0();
    FUN_02031ee4(FUN_02031a74());
    {
        void *fac = (void *)(unsigned long)DAT_overlay_12__0213f2fc[3];
        if (fac) {
            void (**vt)(void *) = *(void (***)(void *))fac;
            if (vt && vt[4]) vt[4](fac);
        }
    }
    {
        void *node = (void *)(unsigned long)DAT_overlay_12__0213f2fc[0];
        if (node) {
            void (**vt)(void *) = *(void (***)(void *))node;
            if (vt && vt[2]) vt[2](node);
            DAT_overlay_12__0213f2fc[0] = 0u;
        }
    }
    if (DAT_02101dd4) FUN_020b9f68(DAT_02101dd4);
    FUN_02050db4();
}

/* ============================================================================
 * Missing ov012 shop/facility fade starter, callbacks, & vtable methods
 * ============================================================================ */

/* ov012 0x02131fd8 (called via tail-call from FUN_overlay_12__02131fd0):
 * Start screen fade/transition and record pending fade state at self+44/+48. */
int func_02131fd8(u8 *self, int mode) {
    if (FUN_020c2d94(mode, 2, 0) != 0) {
        *(s32 *)(self + 48) = mode;
        *(s32 *)(self + 44) = 1;
        return 1;
    }
    return 0;
}

/* ov012 0x0212afd0: Companion callback paired with FUN_overlay_12__0212af68 */
void FUN_overlay_12__0212afd0(void) {
    u8 *p = DAT_overlay_12__0213f2c0;
    if (p && *(s32 *)(p + 64) == 3) {
        FUN_overlay_12__0212b19c(p, 2, 0, -1, (void *)0, (void *)FUN_overlay_12__0212af68);
    }
}

/* ov012 0x02127e94: Explicit vtable dispatch override (avoids C++ devirtualization
 * of value-member Renderer_02127e94::get / lookup into unresolved mangled symbols). */
void FUN_overlay_12__02127e94(u8 *self) {
    u8 *r = self + 20;
    void **vt = *(void ***)r;
    typedef void *(*get_fn)(void *);
    typedef void *(*lookup_fn)(void *, int);
    void *text = ((get_fn)vt[2])(r);
    if (text) {
        int i, y = 31;
        for (i = 0; i < 2; i++, y += 17) {
            FUN_020c3788(text, ((lookup_fn)vt[3])(r, i), 10, y, 2u);
        }
        FUN_020c3788(text, ((lookup_fn)vt[3])(r, 21), 18, 177, 2u);
    }
}

/* ov012 0x0212bca0 (vtable slot 0x0213862c): Shop/facility quantity confirm cb */
int FUN_overlay_12__0212bca0(int qty) {
    u8 *p = DAT_overlay_12__0213f2c0;
    int slot;
    if (!p || qty < 0) return 0;
    slot = (int)(s32)(unsigned long)FUN_overlay_12__0212bc2c(p);
    if (slot == -1) return 0;
    if ((u32)qty == FUN_overlay_12__0212be3c(p + 112, slot)) {
        FUN_020c193c(0u, 0u, 0, 0u, -1);
        return 1;
    }
    if (!FUN_overlay_12__0212bf0c(p + 112, slot, qty)) return 0;
    if (slot == 7) {
        FUN_020c193c(5u, 3u, 0, 0u, -1);
    } else {
        FUN_020c193c(0u, 0u, 0, 0u, -1);
    }
    FUN_overlay_12__0212aadc(p);
    FUN_overlay_12__02129e34(p, slot);
    return 1;
}

/* ov012 0x0212ce78 (slot 0x02138900): Title condition checker (item catalog) */
int FUN_overlay_12__0212ce78(u8 *cond) {
    u8 *save = (u8 *)FUN_020a0ce8() + 36;
    s32 kind = *(s32 *)(cond + 4);
    if (kind == 15) {
        u32 cnt = FUN_overlay_12__0212d2e8(save, *(s32 *)(cond + 8));
        return ((s32)cnt >= *(s32 *)(cond + 12)) ? 1 : 0;
    }
    if (kind == 18) {
        const u8 *key = g_ov012_mem + (0x021388d0u - 0x0211e640u) + (*(s32 *)(cond + 8) * 4);
        return FUN_overlay_12__0212d354(save, key);
    }
    return 0;
}

/* ov012 0x0212ceb8 (slot 0x02138908): Title condition checker (quest/mission records) */
int FUN_overlay_12__0212ceb8(u8 *cond) {
    u8 *rec = (u8 *)FUN_020a0ce8() + 404;
    s32 kind = *(s32 *)(cond + 4);
    if (kind == 3) {
        s16 v = *(s16 *)(rec + (*(s32 *)(cond + 8) * 2));
        s16 req = (s16)*(s32 *)(cond + 12);
        return (v >= req) ? 1 : 0;
    }
    if (kind == 4) {
        u8 *row = rec + (*(s32 *)(cond + 8) * 58);
        int i, cnt = 0;
        for (i = 0; i < 15; i++) {
            if (*(s16 *)(row + 14 + i * 2) > 0) cnt++;
        }
        return (cnt >= *(s32 *)(cond + 12)) ? 1 : 0;
    }
    if (kind == 5) {
        u8 v = *(u8 *)(rec + *(s32 *)(cond + 8) + 194);
        u8 req = (u8)*(s32 *)(cond + 12);
        return (v >= req) ? 1 : 0;
    }
    if (kind == 19) {
        u8 *col = rec + (*(s32 *)(cond + 8) * 2);
        int i, sum = 0;
        for (i = 0; i < 3; i++) {
            sum += (int)*(s16 *)(col + i * 58 + 14);
        }
        return (sum >= *(s32 *)(cond + 12)) ? 1 : 0;
    }
    return 0;
}

/* ov012 0x0212cf68 (slot 0x02138910): Title condition checker (playtime/difficulty flags) */
int FUN_overlay_12__0212cf68(u8 *cond) {
    u8 *save = (u8 *)FUN_020a0ce8();
    s32 kind = *(s32 *)(cond + 4);
    u16 fl = *(u16 *)(save + 4);
    if (kind == 9)  return (((fl >> 3) & 7u) == 7u) ? 1 : 0;
    if (kind == 10) return ((fl & 1u) != 0u) ? 1 : 0;
    if (kind == 11) return ((fl & 2u) != 0u) ? 1 : 0;
    if (kind == 12) return ((fl & 4u) != 0u) ? 1 : 0;
    if (kind == 14) return (*(u32 *)(save + 0) >= *(u32 *)(cond + 12)) ? 1 : 0;
    if (kind == 16) return ((s8)save[6] >= (s8)*(s32 *)(cond + 12)) ? 1 : 0;
    if (kind == 17) return ((fl & 0x80u) != 0u) ? 1 : 0;
    if (kind == 22) return ((fl & 0x40u) != 0u) ? 1 : 0;
    return 0;
}

/* ov012 0x02126468 (vtable slot 0x0213de00): Facility sub-menu state machine (9 states) */
int FUN_overlay_12__02126468(u8 *self) {
    FUN_overlay_12__02126c08();
    switch (*(s32 *)(self + 4)) {
    case 0:
        if (!FUN_overlay_12__02132390()) return 0;
        if (FUN_overlay_12__02126c78(self)) {
            FUN_overlay_12__021268b4(self, 1u);
            return 0;
        }
        if (*(void **)(self + 24)) {
            FUN_overlay_12__02126728(self);
            if (FUN_overlay_12__02125fd8(*(void **)(self + 24)) >= 0) {
                FUN_overlay_12__021268b4(self, 8u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__021268b4(self, 8u);
            }
        }
        return 0;
    case 1:
        if (FUN_overlay_12__02126cb8()) {
            FUN_overlay_12__021268b4(self, 2u);
            return 0;
        }
        if (*(void **)(self + 24)) {
            FUN_overlay_12__02126728(self);
            if (FUN_overlay_12__02125fd8(*(void **)(self + 24)) >= 0) {
                FUN_overlay_12__021268b4(self, 8u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__021268b4(self, 8u);
            }
        }
        return 0;
    case 2:
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            FUN_overlay_12__021268b4(self, 8u);
            return 0;
        }
        if (*(s32 *)(self + 16) >= 0) {
            FUN_overlay_12__021268b4(self, 3u);
        }
        return 0;
    case 3:
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            FUN_overlay_12__021268b4(self, 2u);
            return 0;
        }
        if (*(s32 *)(self + 20) >= 0) {
            FUN_overlay_12__021268b4(self, 4u);
        }
        return 0;
    case 4:
        if (*(void **)(self + 24)) {
            int r = FUN_overlay_12__02125fd8(*(void **)(self + 24));
            if (r == 0) {
                FUN_overlay_12__021268b4(self, 5u);
            } else if (r == 1) {
                FUN_overlay_12__021268b4(self, 3u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__021268b4(self, 3u);
            }
        }
        return 0;
    case 5:
        if (FUN_overlay_12__02126d68(self)) {
            if (FUN_overlay_12__02126f38(self)) {
                FUN_overlay_12__021268b4(self, 6u);
                return 0;
            }
            if (FUN_overlay_12__02126df8(self)) {
                FUN_overlay_12__02126dac(self);
            }
            FUN_020c193c(0u, 23u, 0, 0u, -1);
            FUN_overlay_12__021268b4(self, 7u);
            return 0;
        }
        if (*(void **)(self + 24)) {
            FUN_overlay_12__02126728(self);
            if (FUN_overlay_12__02125fd8(*(void **)(self + 24)) >= 0) {
                FUN_overlay_12__021268b4(self, 2u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__021268b4(self, 2u);
            }
        }
        return 0;
    case 6:
        if (*(void **)(self + 24)) {
            FUN_overlay_12__02126728(self);
            if (FUN_overlay_12__02125fd8(*(void **)(self + 24)) >= 0) {
                FUN_overlay_12__021268b4(self, 3u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__021268b4(self, 2u);
            }
        }
        return 0;
    case 7:
        if (*(void **)(self + 24)) {
            if (FUN_overlay_12__02125fd8(*(void **)(self + 24)) >= 0) {
                FUN_overlay_12__021268b4(self, 0u);
            }
        }
        return 0;
    case 8:
        return (DAT_overlay_12__0213f2dc == (u8 *)0) ? 1 : 0;
    default:
        return 0;
    }
}

/* ov012 0x02127114 (vtable slot 0x0213de1c): Facility sub-menu state machine (7 states) */
int FUN_overlay_12__02127114(u8 *self) {
    FUN_overlay_12__02127748();
    switch (*(s32 *)(self + 4)) {
    case 0:
        if (!FUN_overlay_12__02132390()) return 0;
        if (FUN_overlay_12__021275b0(self)) {
            FUN_overlay_12__02127484(self, 1u);
            return 0;
        }
        if (*(void **)(self + 16)) {
            FUN_overlay_12__02127310(self);
            if (FUN_overlay_12__02125fd8(*(void **)(self + 16)) >= 0) {
                FUN_overlay_12__02127484(self, 6u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__02127484(self, 6u);
            }
        }
        return 0;
    case 1:
        if (FUN_020bbf6c(2u)) {
            FUN_overlay_12__02127484(self, 6u);
            return 0;
        }
        if (*(s32 *)(self + 20) >= 0) {
            FUN_overlay_12__02127484(self, 2u);
        }
        return 0;
    case 2:
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            FUN_overlay_12__02127484(self, 1u);
            return 0;
        }
        if (*(void **)(self + 16) && FUN_overlay_12__02125fd8(*(void **)(self + 16)) >= 0) {
            *(s32 *)(self + 24) = FUN_overlay_12__02125fd8(*(void **)(self + 16));
            FUN_overlay_12__02127484(self, 3u);
        }
        return 0;
    case 3:
        if (*(void **)(self + 16)) {
            int r = FUN_overlay_12__02125fd8(*(void **)(self + 16));
            if (r == 0) {
                FUN_overlay_12__02127484(self, 4u);
            } else if (r == 1) {
                FUN_overlay_12__02127484(self, 2u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__02127484(self, 2u);
            }
        }
        return 0;
    case 4:
        if (FUN_overlay_12__021277b0(self)) {
            if (FUN_overlay_12__021278ac(self)) {
                FUN_overlay_12__02127860(self);
            }
            FUN_020c193c(0u, 23u, 0, 0u, -1);
            FUN_overlay_12__02127484(self, 5u);
            return 0;
        }
        if (*(void **)(self + 16)) {
            FUN_overlay_12__02127310(self);
            if (FUN_overlay_12__02125fd8(*(void **)(self + 16)) >= 0) {
                FUN_overlay_12__02127484(self, 1u);
            } else if (FUN_020bbf6c(2u)) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                FUN_overlay_12__02127484(self, 1u);
            }
        }
        return 0;
    case 5:
        if (*(void **)(self + 16) && FUN_overlay_12__02125fd8(*(void **)(self + 16)) >= 0) {
            FUN_overlay_12__02127484(self, 0u);
        }
        return 0;
    case 6:
        return (DAT_overlay_12__0213f2dc == (u8 *)0) ? 1 : 0;
    default:
        return 0;
    }
}

/* ============================================================================
 * Live Native Shop / Facility UI State Export (psz-godot ShopColumns layout)
 * ============================================================================ */
extern int   FUN_0209ca8c(char *, u8 *);
extern void *FUN_0209e0b0(u8 *);
extern void *FUN_02084568(void *);
extern void *FUN_020845a8(u8 *);
extern void *FUN_020845fc(u8 *);
extern void *FUN_02084638(u8 *);
extern void *FUN_020b00ac(void *, int);
extern void *FUN_020b07b0(void *);
extern void *FUN_020b0828(void *);
extern int   FUN_020b5b64(void *, void *, int);
extern int   FUN_020b5e54(void *, void *, int);
extern int   FUN_020b5c64(void *, void *, int);
extern int   FUN_020b5d54(void *, void *, int);
extern int   FUN_020b5f5c(void *, void *, int);
extern void  FUN_02039534(void *, const void *);
extern int   FUN_02087138(void *);

extern int   FUN_overlay_12__0213220c(void);
extern void *FUN_overlay_12__02132020(int, void *);
extern void *FUN_overlay_12__02135118(const void *, int);
extern u8   *DAT_overlay_12__0213f2f4;
extern u8   *DAT_overlay_12__0213f31c;
extern void *DAT_overlay_12__0213f330[];
extern const int DAT_overlay_12__0213be38[];
extern const int DAT_overlay_12__0213c16c[];
extern const int DAT_overlay_12__0213c174[];
extern const u8  DAT_overlay_12__0213bf68[];

static void shop_zero_bytes(void *p, u32 n) {
    u8 *b = (u8 *)p;
    u32 i;
    for (i = 0; i < n; i++) b[i] = 0u;
}

static void shop_copy_clean(char *dst, int cap, const char *src) {
    int out = 0;
    if (!dst || cap <= 0) return;
    if (!src) { dst[0] = '\0'; return; }
    while (*src && out < cap - 1) {
        u8 c = (u8)*src++;
        if (c == 0x0au || c == 0x0du) {
            if (out > 0 && dst[out - 1] != ' ') dst[out++] = ' ';
        } else if (c >= 0x20u && c < 0x7fu) {
            dst[out++] = (char)c;
        }
    }
    while (out > 0 && dst[out - 1] == ' ') out--;
    dst[out] = '\0';
}

static void shop_copy_multiline(char *dst, int cap, const char *src) {
    int out = 0;
    if (!dst || cap <= 0) return;
    if (!src) { dst[0] = '\0'; return; }
    while (*src && out < cap - 1) {
        u8 c = (u8)*src++;
        if (c == 0x0au) {
            dst[out++] = '\n';
        } else if (c >= 0x20u && c < 0x7fu) {
            dst[out++] = (char)c;
        }
    }
    dst[out] = '\0';
}

static int shop_append_str(char *dst, int cap, int pos, const char *s) {
    if (!s) return pos;
    while (*s && pos < cap - 1) dst[pos++] = *s++;
    dst[pos] = '\0';
    return pos;
}

static int shop_append_int(char *dst, int cap, int pos, s32 v) {
    char tmp[16];
    int n = 0;
    u32 uv;
    if (v < 0) {
        if (pos < cap - 1) dst[pos++] = '-';
        uv = (u32)(-(v + 1)) + 1u;
    } else {
        uv = (u32)v;
    }
    if (uv == 0u) {
        tmp[n++] = '0';
    } else {
        while (uv > 0u && n < 15) {
            tmp[n++] = (char)('0' + (uv % 10u));
            uv /= 10u;
        }
    }
    while (n > 0 && pos < cap - 1) dst[pos++] = tmp[--n];
    dst[pos] = '\0';
    return pos;
}

static void shop_add_stat(PszShopUiState *out, const char *lbl, const char *val, s32 delta) {
    if (out->stat_count >= PSZ_SHOP_MAX_STATS) return;
    PszShopStatRow *r = &out->stats[out->stat_count++];
    shop_copy_clean(r->label, (int)sizeof(r->label), lbl);
    shop_copy_clean(r->value, (int)sizeof(r->value), val);
    r->delta = delta;
}

static void shop_add_stat_cmp(PszShopUiState *out, const char *lbl, s32 val, s32 delta) {
    char buf[20];
    int p = 0;
    p = shop_append_int(buf, (int)sizeof(buf), p, val);
    if (delta != 0) {
        p = shop_append_str(buf, (int)sizeof(buf), p, delta > 0 ? " (+" : " (");
        p = shop_append_int(buf, (int)sizeof(buf), p, delta);
        p = shop_append_str(buf, (int)sizeof(buf), p, ")");
    }
    shop_add_stat(out, lbl, buf, delta);
}

static int shop_item_rarity(u8 *item) {
    if (!item) return 1;
    u8 cat = item[0];
    if (cat == 0u) {
        u8 *d = (u8 *)FUN_02084568(item);
        if (d) return (int)(*(u16 *)d & 0x1fu) + 1;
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

static const char *shop_weapon_subtype(u8 sub) {
    /* 1-indexed weapon subtypes verified from retail ARM9 FUN_0209c9fc / name.bin (#101) */
    static const char *const kWeap[] = {
        "Weapon",       /* 0: unused */
        "Saber",        /* 1 */
        "Sword",        /* 2 */
        "Dagger",       /* 3 */
        "Spear",        /* 4 */
        "Claw",         /* 5 */
        "Shield",       /* 6 */
        "Double Saber", /* 7 */
        "Handgun",      /* 8 */
        "Rifle",        /* 9 */
        "Gunblade",     /* 10 */
        "Mech Gun",     /* 11 */
        "Bazooka",      /* 12 */
        "Laser Cannon", /* 13 */
        "Rod",          /* 14 */
        "Wand",         /* 15 */
        "Slicer",       /* 16 */
        "Mag"           /* 17 */
    };
    return (sub < 18u) ? kWeap[sub] : "Weapon";
}

static const char *shop_item_cat_name(u8 *item) {
    if (!item) return "Item";
    if (item[0] == 0u) return shop_weapon_subtype(item[1]);
    if (item[0] == 1u) {
        if (item[1] == 1u) return "Frame";
        if (item[1] == 2u) return "Robe";
        return "Armor";
    }
    if (item[0] == 2u) return "Unit";
    if (item[0] == 3u) {
        if (item[1] == 0u) return "Consumable";
        if (item[1] == 1u) return "Tech Disk";
        if (item[1] == 2u) return "Trap";
        if (item[1] == 3u) {
            if (item[2] <= 18u) return "Element";
            if (item[2] <= 34u) return "Enemy Part";
            if (item[2] <= 38u) return "Scrap";
            if (item[2] == 39u) return "Photon Drop";
            return "Mag Soul";
        }
        if (item[1] == 4u) return "Grinder";
        if (item[1] == 5u) return "Material";
        return "Item";
    }
    return "Item";
}

static u8 *shop_find_active_dialog(void) {
    u8 *lst = DAT_overlay_12__0213f2dc;
    u8 *buy = (u8 *)FUN_overlay_12__02135454();
    u8 *sell = (u8 *)FUN_overlay_12__02135cac();
    u8 *dlg = (u8 *)0;
    if (buy && lst) {
        s32 h = *(s32 *)(buy + 16);
        if (h != -1) dlg = (u8 *)FUN_overlay_12__02132020(h, lst);
    }
    if (!dlg && sell && lst) {
        s32 h = *(s32 *)(sell + 16);
        if (h != -1) dlg = (u8 *)FUN_overlay_12__02132020(h, lst);
    }
    if (!dlg && DAT_overlay_12__0213f324 && lst) {
        s32 h = *(s32 *)(DAT_overlay_12__0213f324 + 12);
        if (h != -1) dlg = (u8 *)FUN_overlay_12__02132020(h, lst);
    }
    if (!dlg && DAT_overlay_12__0213ec98) {
        s32 h = *(s32 *)(DAT_overlay_12__0213ec98 + 0xca8);
        if (h != -1) dlg = (u8 *)FUN_overlay_12__02132020(h, DAT_overlay_12__0213ec98);
    }
    if (dlg) {
        if ((*(s32 *)(dlg + 4) & 1) != 0 || *(s32 *)(dlg + 0x60) > 0) return (u8 *)0;
    }
    return dlg;
}

void psz_ov12_query_shop_ui(PszShopUiState *out) {
    static const char *const kFacTitles[10] = {
        "GUILD COUNTER", "STORAGE", "ITEM TRUNK", "WEAPON SHOP", "CUSTOM SHOP",
        "TITLE COLLECTOR", "PASSWORD MACHINE", "ARMOR SHOP", "ITEM SHOP", "PHOTON COLLECTOR"
    };
    static const char *const kTabNames[4] = { "Weapons", "Armor", "Units", "Items" };
    u32 fm = DAT_0211a3c0;
    u8 *sm = (u8 *)FUN_02086e3c();
    u8 *lst = DAT_overlay_12__0213f2dc;
    u8 *dlg;

    shop_zero_bytes(out, (u32)sizeof(*out));
    out->active = 1;
    out->fac_mode = (s32)fm;
    out->view_mode = 0;
    out->currency_type = (fm == 9u) ? 1 : ((fm == 1u || fm == 2u) ? 2 : 0);
    shop_copy_clean(out->title, (int)sizeof(out->title), (fm < 10u) ? kFacTitles[fm] : "CITY FACILITY");

    if (sm && FUN_02087138(sm) != 0) {
        u8 *pdata = (u8 *)FUN_020870c4(sm);
        if (pdata) out->meseta = *(s32 *)(pdata + 52);
        out->bag_used = FUN_020b0494(sm + 16);
        out->bag_cap  = (s32)*(s16 *)(sm + 24);
    }
    out->photon_drops = FUN_overlay_12__0213220c();

    /* Active Clerk / Confirm / Info Dialog modal */
    dlg = shop_find_active_dialog();
    if (dlg) {
        s32 style = *(s32 *)(dlg + 0x50);
        s32 has_yn = 0;
        if (style >= 0 && style < 16) {
            has_yn = *(const s32 *)(DAT_overlay_12__0213bf68 + style * 24 + 0x14);
        }
        out->dialog_active = has_yn ? 2 : 1;
        out->dialog_cursor = *(s32 *)(dlg + 0x40);
        shop_copy_multiline(out->dialog_text, (int)sizeof(out->dialog_text), (const char *)(dlg + 108));
    }

    /* Case A: Live Item List Singleton (DAT_overlay_12__0213f2dc) */
    if (lst && *(s32 *)(lst + 92) != 0 && (*(s32 *)(lst + 4) & 1) == 0) {
        s32 mode = *(s32 *)(lst + 88);
        s32 has_tabs = *(s32 *)(lst + 80);
        s32 page_idx = *(s32 *)(lst + 96);
        s32 sel = *(s32 *)(lst + 108);
        s32 top = *(s32 *)(lst + 112);
        s32 has_focus = *(s32 *)(lst + 36);
        u8 *page;
        s32 count;
        int i;

        if (page_idx < 0 || page_idx >= 4) page_idx = 0;
        page = lst + 196 + page_idx * 4012;
        count = *(s32 *)(page + 4000);
        if (count < 0) count = 0;
        if (count > 100) count = 100;
        if (sel < 0) sel = 0;
        if (count > 0 && sel >= count) sel = count - 1;

        out->view_mode = 2;
        out->list_has_focus = has_focus ? 1 : 0;
        out->active_tab = has_tabs ? page_idx : 0;
        out->tab_count = has_tabs ? 4 : 1;
        if (has_tabs) {
            for (i = 0; i < 4; i++) {
                shop_copy_clean(out->tab_labels[i], (int)sizeof(out->tab_labels[i]), kTabNames[i]);
            }
        } else {
            const char *single_tab = "Items";
            if (fm == 3u) single_tab = "Weapons";
            else if (fm == 7u) single_tab = "Armor";
            else if (fm == 8u) single_tab = "Items";
            else if (fm == 9u) single_tab = "Exchange";
            else if (fm == 4u) single_tab = "Custom";
            shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]), single_tab);
        }

        if (mode == 1) {
            out->currency_type = 0;
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Buy");
        } else if (mode == 2) {
            out->currency_type = 1;
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Exchange");
        } else if (fm == 1u || fm == 2u) {
            out->currency_type = 2;
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label),
                            FUN_overlay_12__02135454() ? "Withdraw" : "Deposit");
        } else if (FUN_overlay_12__02135cac() != (void *)0) {
            out->currency_type = 0;
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Sell");
        } else if (fm == 4u) {
            out->currency_type = 0;
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Customize");
        } else {
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Select");
        }

        out->item_count = count;
        out->sel = sel;
        out->top = top;

        {
            s32 base = 0;
            s32 n = count;
            if (count > PSZ_SHOP_MAX_ITEMS) {
                base = sel - (PSZ_SHOP_MAX_ITEMS / 2);
                if (base < 0) base = 0;
                if (base + PSZ_SHOP_MAX_ITEMS > count) base = count - PSZ_SHOP_MAX_ITEMS;
                n = PSZ_SHOP_MAX_ITEMS;
            }
            out->row_base = base;
            out->row_count = n;
            for (i = 0; i < n; i++) {
                u8 *ent = page + (base + i) * 40;
                PszShopItemRow *r = &out->items[i];
                char nbuf[32];
                s32 price = *(s32 *)(ent + 0x24);
                nbuf[0] = '\0';
                if (FUN_0209ca8c(nbuf, ent) == 1) {
                    shop_copy_clean(r->name, (int)sizeof(r->name), nbuf);
                } else {
                    shop_copy_clean(r->name, (int)sizeof(r->name), "---");
                }
                r->price = price;
                r->qty = FUN_02084900(ent) ? FUN_020849d4(ent) : 0;
                r->category = ent[0];
                r->rarity = (u8)shop_item_rarity(ent);
                r->equipped = (*(s32 *)(ent + 0x14) != 0) ? 1u : 0u;
                if (mode == 1 && price > 0) r->affordable = (out->meseta >= price) ? 1u : 0u;
                else if (mode == 2 && price > 0) r->affordable = (out->photon_drops >= price) ? 1u : 0u;
                else r->affordable = 1u;
            }
        }

        /* Populate Selected Item Detail Card */
        if (count > 0) {
            u8 *ent = page + sel * 40;
            char nbuf[32];
            const char *desc;
            int rar = shop_item_rarity(ent);
            s32 price = *(s32 *)(ent + 0x24);
            s32 have = 0;

            nbuf[0] = '\0';
            if (FUN_0209ca8c(nbuf, ent) == 1) {
                shop_copy_clean(out->sel_name, (int)sizeof(out->sel_name), nbuf);
            }
            desc = (const char *)FUN_0209e0b0(ent);
            shop_copy_clean(out->sel_desc, (int)sizeof(out->sel_desc), desc ? desc : "");

            out->sel_price = price;
            out->sel_category = (s32)ent[0];
            out->sel_rarity = rar;
            if (mode == 1 && price > 0) out->sel_can_act = (out->meseta >= price) ? 1 : 0;
            else if (mode == 2 && price > 0) out->sel_can_act = (out->photon_drops >= price) ? 1 : 0;
            else out->sel_can_act = 1;

            /* Subtitle: "<Type> · <N>★" */
            {
                int p = 0;
                p = shop_append_str(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, shop_item_cat_name(ent));
                p = shop_append_str(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, "  R");
                p = shop_append_int(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, rar);
            }

            /* Count how many of this item the player already carries */
            if (sm && FUN_02087138(sm) != 0) {
                int inv_n = (int)*(s16 *)(sm + 24);
                int k;
                for (k = 0; k < inv_n; k++) {
                    u8 *it = (u8 *)FUN_020b00ac(sm + 16, k);
                    if (it && it[0] == ent[0] && it[1] == ent[1] && it[2] == ent[2] && it[3] == ent[3]) {
                        have += FUN_02084900(it) ? FUN_020849d4(it) : 1;
                    }
                }
            }
            out->sel_have_qty = have;

            /* Populate real item stats & equip comparison deltas */
            {
                u8 *panel = DAT_overlay_12__0213f2f4;
                void *stat_ctx = panel ? *(void **)(panel + 84 * 4) : (void *)0;
                u8 eq_weap[16], eq_arm[16];
                if (stat_ctx && sm && FUN_02087138(sm) != 0) {
                    FUN_02039534(eq_weap, FUN_020b07b0(sm));
                    FUN_02039534(eq_arm,  FUN_020b0828(sm));
                }
                if (ent[0] == 0u) {
                    u8 *wd = (u8 *)FUN_02084568(ent);
                    if (stat_ctx) {
                        s32 b_atp = FUN_020b5b64(stat_ctx, eq_weap, -1);
                        s32 n_atp = FUN_020b5b64(stat_ctx, ent, -1);
                        s32 b_ata = FUN_020b5d54(stat_ctx, eq_weap, -1);
                        s32 n_ata = FUN_020b5d54(stat_ctx, ent, -1);
                        s32 b_mst = FUN_020b5c64(stat_ctx, eq_weap, -1);
                        s32 n_mst = FUN_020b5c64(stat_ctx, ent, -1);
                        shop_add_stat_cmp(out, "ATP", n_atp, n_atp - b_atp);
                        shop_add_stat_cmp(out, "ATA", n_ata, n_ata - b_ata);
                        if (n_mst != b_mst || n_mst > 0) shop_add_stat_cmp(out, "MST", n_mst, n_mst - b_mst);
                    }
                    if (wd && wd[7] > 0u) {
                        char lvbuf[16];
                        int p = shop_append_str(lvbuf, (int)sizeof(lvbuf), 0, "Lv ");
                        shop_append_int(lvbuf, (int)sizeof(lvbuf), p, (s32)wd[7]);
                        shop_add_stat(out, "Required", lvbuf, 0);
                    }
                } else if (ent[0] == 1u) {
                    u8 *ad = (u8 *)FUN_020845a8(ent);
                    if (stat_ctx) {
                        s32 b_dfp = FUN_020b5e54(stat_ctx, eq_arm, -1);
                        s32 n_dfp = FUN_020b5e54(stat_ctx, ent, -1);
                        s32 b_evp = FUN_020b5f5c(stat_ctx, eq_arm, -1);
                        s32 n_evp = FUN_020b5f5c(stat_ctx, ent, -1);
                        shop_add_stat_cmp(out, "DFP", n_dfp, n_dfp - b_dfp);
                        shop_add_stat_cmp(out, "EVP", n_evp, n_evp - b_evp);
                    }
                    {
                        s32 slots = (s32)((*(u32 *)(ent + 4) >> 22) & 7u);
                        if (slots <= 4) {
                            char sbuf[16];
                            shop_append_int(sbuf, (int)sizeof(sbuf), 0, slots);
                            shop_add_stat(out, "Slots", sbuf, 0);
                        }
                    }
                    if (ad && ad[13] > 0u) {
                        char lvbuf[16];
                        int p = shop_append_str(lvbuf, (int)sizeof(lvbuf), 0, "Lv ");
                        shop_append_int(lvbuf, (int)sizeof(lvbuf), p, (s32)ad[13]);
                        shop_add_stat(out, "Required", lvbuf, 0);
                    }
                } else if (ent[0] == 2u) {
                    if (stat_ctx) {
                        s32 b_atp = FUN_020b5b64(stat_ctx, eq_weap, -1);
                        s32 n_atp = FUN_020b5b64(stat_ctx, ent, 0);
                        s32 b_dfp = FUN_020b5e54(stat_ctx, eq_arm, -1);
                        s32 n_dfp = FUN_020b5e54(stat_ctx, ent, 0);
                        s32 b_evp = FUN_020b5f5c(stat_ctx, eq_arm, -1);
                        s32 n_evp = FUN_020b5f5c(stat_ctx, ent, 0);
                        s32 b_mst = FUN_020b5c64(stat_ctx, eq_weap, -1);
                        s32 n_mst = FUN_020b5c64(stat_ctx, ent, 0);
                        if (n_atp != b_atp) shop_add_stat_cmp(out, "ATP", n_atp, n_atp - b_atp);
                        if (n_dfp != b_dfp) shop_add_stat_cmp(out, "DFP", n_dfp, n_dfp - b_dfp);
                        if (n_evp != b_evp) shop_add_stat_cmp(out, "EVP", n_evp, n_evp - b_evp);
                        if (n_mst != b_mst) shop_add_stat_cmp(out, "MST", n_mst, n_mst - b_mst);
                    }
                }
                /* Always show Owned count & Price for clean psz-godot DetailCard parity */
                {
                    char hbuf[16];
                    shop_append_int(hbuf, (int)sizeof(hbuf), 0, have);
                    shop_add_stat(out, "You Have", hbuf, 0);
                }
                if (price > 0) {
                    char pbuf[20];
                    int p = shop_append_int(pbuf, (int)sizeof(pbuf), 0, price);
                    shop_append_str(pbuf, (int)sizeof(pbuf), p, (out->currency_type == 1) ? " PD" : " M");
                    shop_add_stat(out, "Price", pbuf, 0);
                }
            }
        }
        return;
    }

    /* Case B: Shop Root Menu (Weapon / Armor / Item Shop -> Buy / Sell)
     * NEVER drop to view_mode == 0 (DS bitmap fallback) during fade-in, list init, or exit! */
    if (fm == 3u || fm == 7u || fm == 8u) {
        s32 *sub = DAT_overlay_12__0213ec90 ? *(s32 **)((u8 *)DAT_overlay_12__0213ec90 + 4) : (s32 *)0;
        if (sub && (sub[3] == 1 || (sub[3] == 0 && sub[2] != 1))) {
            int i;
            out->view_mode = 1;
            out->root_count = 2;
            out->root_cursor = (sub[5] >= 0 && sub[5] < 2) ? sub[5] : 0;
            for (i = 0; i < 2; i++) {
                const char *lbl = DAT_overlay_12__0213f31c
                    ? (const char *)FUN_overlay_12__02135118(DAT_overlay_12__0213f31c, DAT_overlay_12__0213be38[i])
                    : (const char *)0;
                shop_copy_clean(out->root_labels[i], (int)sizeof(out->root_labels[i]),
                                (lbl && lbl[0]) ? lbl : (i == 0 ? "Buy" : "Sell"));
            }
            if (!out->dialog_text[0]) {
                const char *greet = DAT_overlay_12__0213f31c
                    ? (const char *)FUN_overlay_12__02135118(DAT_overlay_12__0213f31c, 11)
                    : (const char *)0;
                shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text),
                                (greet && greet[0]) ? greet : "Welcome! How can I help you?");
            }
            return;
        }
        /* Transitioning between Root <-> Item List or exiting shop: stay native (3) to prevent DS flash! */
        out->view_mode = 3;
        return;
    }

    /* Case C: Item Trunk (mode 2) Root Menu & Transitions (Deposit / Withdraw / Meseta) */
    if (fm == 2u) {
        s32 *sub = DAT_overlay_12__0213ec8c ? *(s32 **)((u8 *)DAT_overlay_12__0213ec8c + 4) : (s32 *)0;
        if (sub && (sub[3] == 1 || (sub[3] == 0 && sub[2] != 1))) {
            int cnt = (sub[7] == 1) ? 3 : 2;
            int i;
            out->view_mode = 1;
            out->root_count = cnt;
            out->root_cursor = (sub[5] >= 0 && sub[5] < cnt) ? sub[5] : 0;
            for (i = 0; i < cnt; i++) {
                const char *lbl = DAT_overlay_12__0213f330[0]
                    ? (const char *)FUN_overlay_12__02135118(DAT_overlay_12__0213f330[0],
                        (sub[7] == 1) ? DAT_overlay_12__0213c174[i] : DAT_overlay_12__0213c16c[i])
                    : (const char *)0;
                const char *fb = (i == 0) ? "Deposit" : ((i == 1) ? "Withdraw" : "Meseta");
                shop_copy_clean(out->root_labels[i], (int)sizeof(out->root_labels[i]),
                                (lbl && lbl[0]) ? lbl : fb);
            }
            if (!out->dialog_text[0] && DAT_overlay_12__0213f330[0]) {
                const char *greet = (const char *)FUN_overlay_12__02135118(DAT_overlay_12__0213f330[0], 11);
                shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text),
                                (greet && greet[0]) ? greet : "Select an option.");
            }
            return;
        }
        /* Keep native during Trunk fade/list transitions (except Meseta numeric input sub-screen!) */
        if (!(sub && sub[3] == 2 && sub[5] == 2)) {
            out->view_mode = 3;
            return;
        }
    }

    /* Case D: Photon Collector (mode 9) — goes directly into Item List; stay native during fade/exit! */
    if (fm == 9u) {
        out->view_mode = 3;
        return;
    }
}

/* ============================================================================
 * Seamless Live-3D In-Game City Facility Engine (GS == 1 / Dairon City)
 *
 * When the player walks up to ANY interactive city counter in Dairon City and
 * presses A, instead of cutting out of the 3D world into GS == 8, we stay 100%
 * live inside the 3D world:
 *   - mode 0: Guild Quest Counter (Accept Quest / Free Field / Cancel Quest)
 *   - mode 1: Item Storage (Personal Trunk + Joint Trunk Deposit / Withdraw)
 *   - mode 2: Weapon & Armor Shop (3-tab Weapons/Armor/Units + 4-tab Sell)
 *   - mode 3: Item Shop (shop4.narc + 4-tab Sell)
 *   - mode 4: Custom Shop (Element Boost + Fortify Weapon)
 *   - mode 5: Photon Collector in Sewer (shop5.narc, Photon Drops currency)
 *   - mode 6: Enemy Collector in Sewer (17 Enemy Parts -> rare Enemy Weapons)
 *   - mode 7: Rare Weapon Shop (shop6.narc + 4-tab Sell)
 *   - mode 8: Rare Armor Shop (shop7.narc + 4-tab Sell)
 *   - mode 9: Title Collector / Records (glides camera first, then GS == 8)
 *
 * Camera smoothly glides to a fixed front-of-NPC portrait angle, player + Mag
 * turn invisible, translucent ShopColumns glass UI floats on the left while
 * the live animated 3D NPC & city remain unobstructed on the right, and on exit
 * the camera glides smoothly back behind the player.
 * ============================================================================ */
extern void *DAT_02108c74[];
extern void *DAT_02108d04;
extern u8    DAT_020f8e08[];
extern u8    DAT_0211a3c4[];
extern u8    DAT_overlay_12__0213bec0[];
extern int   FUN_02033418(void *, int, int);
extern int   FUN_02033448(void *, u32, u32, u32, u32);
extern void  FUN_020343b4(void *);
extern void  FUN_02034600(void *);
extern int   FUN_020bbf94(u32);
extern int   FUN_020bbfa8(u32);
extern void *FUN_02072af0(void);
extern void  FUN_02072c20(void *, int, int);
extern int   FUN_020b077c(void *);
extern int   FUN_020b07f4(void *);
extern int   FUN_020b086c(void *);
extern int   FUN_020b08e4(u32, u32);
extern void  FUN_020a11b4(int);
extern int   FUN_02084bf8(const void *);
extern int   FUN_02089928(void *, u32);
extern int   FUN_0204dbf0(void *, u32, int);
extern void *FUN_0203955c(void *);
extern void *FUN_02045990(void *, const void *);
extern void  FUN_0209bf08(void *, int);
extern void *FUN_02031c98(void *);
extern void *FUN_02031cb8(void *, int, int);
extern int   FUN_02032208(void *, int, int, int, int);
extern void *FUN_020942dc(void *, int);
extern void  FUN_02094338(void *, void *);
extern void *FUN_02078cb8(void);
extern int   FUN_020b025c(void *, void *);
extern int   FUN_0209ca50(void *, void *, int);
extern void  FUN_02080068(void *, void *);
extern void  FUN_overlay_12__021321f4(void *);
extern void  FUN_overlay_12__02134784(u32);
extern u32   FUN_overlay_12__02134214(void);
extern int   FUN_overlay_12__021344e4(void);
extern void *FUN_overlay_12__021344bc(int);
extern int   FUN_overlay_12__021344f8(u32);
extern void  FUN_overlay_12__02134810(void);
extern int   FUN_overlay_12__02126ea8(void *, void *);
extern int   FUN_overlay_12__02126cfc(void *, void *);
extern int   FUN_overlay_12__02126ec4(void *, void *, int);
extern int   FUN_overlay_12__02134ae8(u8 *);
extern int   FUN_overlay_12__02127948(void *, void *);
extern int   FUN_overlay_12__021277f4(void *, void *);
extern void  FUN_overlay_12__02135f68(u8 *, u32);
extern void  FUN_overlay_12__021341d4(u32, u32);
extern int   FUN_overlay_12__021204e4(void *, int);
extern int   FUN_overlay_12__02120600(void *, int);
extern int   FUN_overlay_12__0212d3b8(void *, int, int);
extern int   FUN_02087254(void *);
extern void  psz_ensure_joint_trunk_loaded(void);
extern void *FUN_02031c74(void *);
extern void *FUN_02096488(void);
extern int   FUN_02096958(void *, int *);
extern void *FUN_02099444(void);
extern void  psz_npc_party_apply(const s32 *opt_ids, int opt_cnt);

enum {
    INLINE_SHOP_CLOSED       = 0,
    INLINE_SHOP_ENTERING     = 1,
    INLINE_SHOP_ROOT         = 2,
    INLINE_SHOP_BUY          = 3,
    INLINE_SHOP_SELL         = 4,
    INLINE_SHOP_EXITING      = 5,
    INLINE_SHOP_PRE_GS8      = 6,
    INLINE_CUSTOM_WEAPON     = 7,
    INLINE_CUSTOM_SUB        = 8,
    INLINE_STORAGE_LIST      = 9,
    INLINE_QUEST_LIST        = 10,
    INLINE_ENEMY_LIST        = 11,
    INLINE_PARTY_WAIT_QUEST  = 12,
    INLINE_PARTY_SELECT      = 13
};

enum {
    IDLG_ACT_NONE            = 0,
    IDLG_ACT_BUY             = 1,
    IDLG_ACT_SELL            = 2,
    IDLG_ACT_CUSTOM_ELEMENT  = 3,
    IDLG_ACT_CUSTOM_FORTIFY  = 4,
    IDLG_ACT_STORAGE_MOVE    = 5,
    IDLG_ACT_QUEST_ACCEPT    = 6,
    IDLG_ACT_QUEST_CANCEL    = 7,
    IDLG_ACT_ENEMY_FORGE     = 8,
    IDLG_ACT_QUEST_REPORT    = 9
};

typedef struct {
    s32 id;
    s32 cat;            /* 0=Free Field, 1=Story Mission, 2=Side Quest */
    s8  title_idx;
    s8  desc_idx;
    u8  stars;
    u8  cleared;
    const u8 *row_ptr;
} InlineQuestEntry;

typedef struct {
    int  recipe_idx;    /* 0..16 in DAT_overlay_12__0213bec0 */
    int  bag_slot;
    s32  price;
    u8   out_head[4];
} InlineEnemyEntry;

typedef struct {
    int  phase;
    int  mode;           /* 0=Quest, 1=Storage, 2=Weapon/Armor, 3=Item, 4=Custom, 5=Photon, 6=Enemy, 7/8=Rare, 9=Title */
    u32 *trigger_self;   /* FUN_02076d20 city facility interactable */
    int  exit_cooldown;  /* frames before trigger_self[18] unlocks */
    int  catalog_ready;  /* 0=loading, 1=loaded, 2=failed, 3=not needed */
    int  load_ticks;
    int  pre_gs8_hold;   /* frames held at blend=4096 before handing off to GS==8 */
    int  quest_loaded_by_us;

    /* Root menu */
    int  root_cursor;

    /* Buy / Photon Collector */
    int  buy_tab;        /* 0=Weapons, 1=Armor, 2=Units (used by mode==2) */
    int  buy_sel;
    int  buy_top;

    /* Sell Inventory (4 tabs) */
    int  sell_tab;       /* 0..3 */
    int  sell_sel[4];
    int  sell_top[4];
    int  sell_counts[4];
    int  sell_slots[4][40];
    int  sell_prices[4][40];
    u8   sell_equipped[4][40];

    /* Custom Shop (mode == 4: Element Boost / Fortify Weapon) */
    int  custom_op;      /* 0=Element Boost, 1=Fortify Weapon */
    int  custom_weap_cnt;
    int  custom_weap_sel;
    int  custom_weap_slots[40];
    s32  custom_weap_fees[40];
    u8   custom_weap_eq[40];
    int  custom_chosen_slot;
    s32  custom_chosen_fee;
    int  custom_mat_cnt;
    int  custom_mat_sel;
    int  custom_mat_slots[40];
    int  custom_mat_effects[40];
    int  custom_attr_sel; /* 0..3 -> stat 1..4 (Native/Beast/Machine/Dark) */

    /* Item Storage (mode == 1: Personal/Joint Deposit/Withdraw) */
    int  storage_op;     /* 0=Dep Personal, 1=Wdr Personal, 2=Dep Joint, 3=Wdr Joint */
    int  storage_tab;    /* 0..3 */
    int  storage_dirty;  /* 1 if any item was deposited/withdrawn -> auto-save on exit */
    int  storage_sel[4];
    int  storage_counts[4];
    int  storage_slots[4][100];
    u8   storage_equipped[4][100];

    /* Guild Quest Counter (mode == 0) */
    int  quest_mode;     /* 0=Accept Quest (Story+Side), 1=Free Field */
    int  quest_diff;     /* 0=Normal, 1=Hard, 2=Super Hard */
    int  quest_diff_cnt; /* 1..3 */
    int  quest_cnt;
    int  quest_sel;
    InlineQuestEntry quests[48];

    /* Guild Counter NPC Party Member Selection (#94/#96, Single-Play) */
    int   party_from_root; /* 0=post-quest accept, 1=opened from Guild root menu */
    int   party_wait_ticks;
    void *party_prev_quest_rec; /* previous FUN_02031c74 ptr so switching quests waits for new .rel */
    int   party_avail_cnt; /* 0..5 unlocked NPC partners */
    int  party_avail_ids[5];
    u8   party_locked[5]; /* 1=mandatory for active quest (cannot unselect) */
    u8   party_selected[5];
    int  party_sel;       /* 0=Confirm Party, 1..party_avail_cnt=partner rows */

    /* Enemy Collector (mode == 6) */
    int  enemy_cnt;
    int  enemy_sel;
    InlineEnemyEntry enemies[17];

    /* Confirm / Info dialog */
    int  dlg_mode;       /* 0=none, 1=info, 2=yes/no confirm */
    int  dlg_cursor;     /* 0=Yes, 1=No */
    int  dlg_action;     /* IDLG_ACT_* */
    char dlg_text[128];
    int  toast_ticks;
    char toast_text[128];

    /* 3D camera glide & player invisibility */
    s32  blend_prev;     /* 0..4096 */
    s32  blend_curr;     /* 0..4096 */
    int  cam_locked;
    u8  *npc_obj;
    s32  player_pos[3];
    s32  npc_pos[3];
    s32  hide_radius;
    s32  shop_eye[3];
    s32  shop_tgt[3];
    s32  shop_up[3];
} InlineShopState;

static InlineShopState g_inline_shop;

static inline s32 ishop_abs32(s32 v) { return v < 0 ? -v : v; }

static u32 ishop_isqrt64(u64 x) {
    u64 res = 0;
    u64 bit = 1ULL << 62;
    while (bit > x) bit >>= 2;
    while (bit != 0) {
        if (x >= res + bit) { x -= res + bit; res = (res >> 1) + bit; }
        else { res >>= 1; }
        bit >>= 2;
    }
    return (u32)res;
}

static s32 ishop_dist_xz(s32 ax, s32 az, s32 bx, s32 bz) {
    s64 dx = (s64)ax - (s64)bx;
    s64 dz = (s64)az - (s64)bz;
    return (s32)ishop_isqrt64((u64)(dx * dx + dz * dz));
}

static int ishop_has_pending_quest(void) {
    s32 *pend = (s32 *)FUN_02078cb8();
    return (pend && pend[2] >= 0) ? 1 : 0;
}

static const char *ishop_greeting(int mode) {
    if (mode == 0) {
        if (ishop_has_pending_quest()) {
            return "Quest complete! Select 'Report Quest Complete' to claim your reward.";
        }
        return "Welcome to the Hunters Guild! Select a quest or explore Free Field.";
    }
    if (mode == 1) return "Welcome to Item Storage! Store or retrieve gear from your trunks.";
    if (mode == 2) return "Welcome to the Weapon & Armor Shop! Browse Weapons, Armor, or Units.";
    if (mode == 3) return "Welcome to the Item Shop! Stock up before heading out.";
    if (mode == 4) return "Welcome to the Custom Shop! Boost weapon Elements or Fortify attributes.";
    if (mode == 5) return "Bring me Photon Drops and I will trade you rare goods.";
    if (mode == 6) return "Bring me Enemy Parts and I will craft them into rare weapons!";
    if (mode == 7) return "Welcome! Take a look at our special weapons.";
    if (mode == 8) return "Welcome! Take a look at our special armor.";
    return "Welcome! How can I help you?";
}

/* Decode retail 16-byte PSZ NPC partner name from apc_param.zarc (FUN_02099444()+68) */
static void ishop_get_npc_name(int npc_id, char *dst, int cap) {
    static const char *const kFallbackNames[5] = { "Kai", "Sarisa", "Ogi", "Ogi", "Reve" };
    u8 *apc = (u8 *)FUN_02099444();
    u8 *tbl = (apc && npc_id >= 0 && npc_id < 5) ? *(u8 **)(apc + 68) : (u8 *)0;
    if (tbl) {
        const u8 *rec = tbl + 16 * npc_id;
        int out = 0, i;
        if (rec[0] == 1u) {
            for (i = 0; i < 14 && out + 1 < cap; i++) {
                u8 c = rec[2 + i];
                if (c == 0u || c == 1u) break;
                if (c < 0x20u) continue;
                dst[out++] = (c <= 0x7eu) ? (char)c : '?';
            }
        } else {
            for (i = 0; i < 7 && out + 1 < cap; i++) {
                u16 ch = (u16)(rec[2 + i * 2] | ((u16)rec[2 + i * 2 + 1] << 8));
                if (ch == 0u || ch == 1u) break;
                if (ch < 0x20u) continue;
                if (ch <= 0x7eu) dst[out++] = (char)ch;
                else if (ch >= 0xff01u && ch <= 0xff5eu) dst[out++] = (char)(ch - 0xff01u + 0x21u);
                else if (ch == 0x3000u) dst[out++] = ' ';
                else dst[out++] = '?';
            }
        }
        while (out > 0 && dst[out - 1] == ' ') out--;
        dst[out] = '\0';
        if (out > 0) return;
    }
    shop_copy_clean(dst, cap, (npc_id >= 0 && npc_id < 5) ? kFallbackNames[npc_id] : "Partner");
}

/* Count unlocked NPC partners in Single-Play (retail save progress bits 36..40 at pdata+0xd4c). */
static int ishop_can_select_party(void) {
    u8 *sm;
    u8 *pdata;
    int i;
    if (!FUN_02084be8(DAT_0211a51c)) return 0;
    sm = (u8 *)FUN_02086e3c();
    if (!sm || FUN_02087138(sm) == 0) return 0;
    pdata = (u8 *)FUN_020870c4(sm);
    if (!pdata) return 0;
    for (i = 0; i < 5; i++) {
        int bit = i + 36;
        if (*(u32 *)(pdata + 0xd4c + (bit / 32) * 4) & (1u << (bit % 32))) {
            return 1;
        }
    }
    return 0;
}

/* Build Single-Screen NPC Party list using exact retail ov012 logic (FUN_overlay_12__021225b0):
 * - Mandatory story partners from active quest's mission record (+0x3b/+0x40) are locked ON
 * - Unlocked partners from pdata+0xd4c bits 36..40 (with retail Ogi id 2 vs 3 exclusivity)
 * - Preserves currently active optional partners from FUN_02096488() (up to 3 total).
 * Returns count of toggleable (non-locked) unlocked partners. */
static int ishop_build_party_list(void) {
    typedef struct { s32 lo, hi; s8 disabled[2]; s8 ids[3]; s8 pad[3]; } PartyRule;
    u8 *sm = (u8 *)FUN_02086e3c();
    u8 *pdata = (sm && FUN_02087138(sm) != 0) ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
    u8 *record = (u8 *)FUN_02031c74(FUN_02031a74());
    u8 *npc_m = (u8 *)FUN_02096488();
    int level = pdata ? *(s32 *)(pdata + 0xd38) : 0;
    int mandatory[3] = { -1, -1, -1 };
    int mand_cnt = 0;
    int cur_opt[3] = { -1, -1, -1 };
    int cur_opt_cnt = 0;
    int chosen_ogi = -1, last_ogi = -1;
    int avail_ids[5];
    int avail_cnt = 0;
    int i, j, k, sel_cnt = 0, toggleable = 0;

    g_inline_shop.party_avail_cnt = 0;
    g_inline_shop.party_sel = 0;
    for (i = 0; i < 5; i++) {
        g_inline_shop.party_avail_ids[i] = -1;
        g_inline_shop.party_locked[i] = 0u;
        g_inline_shop.party_selected[i] = 0u;
    }
    if (!pdata) return 0;

    /* 1. Extract mandatory story partners from active quest mission record */
    if (record) {
        int rcount = (int)record[0x3b];
        const PartyRule *rule = *(const PartyRule **)(record + 0x40);
        if (rule) {
            for (i = 0; i < rcount; i++, rule++) {
                if (rule->disabled[0] == 0 && rule->disabled[1] == 0) {
                    int lo_ok = (rule->lo < 0 || rule->lo <= level);
                    int hi_ok = (rule->hi < 0 || level <= rule->hi);
                    if (lo_ok && hi_ok) {
                        for (j = 0; j < 3 && mand_cnt < 3; j++) {
                            int id = (int)rule->ids[j];
                            if (id >= 0 && id < 5) {
                                int dup = 0;
                                for (k = 0; k < mand_cnt; k++) if (mandatory[k] == id) dup = 1;
                                if (!dup) mandatory[mand_cnt++] = id;
                            }
                        }
                    }
                }
            }
        }
    }

    /* 2. Collect currently selected/active optional partners from npc_m */
    if (npc_m) {
        int active_n = *(s32 *)(npc_m + 4);
        u16 opt_mask = *(u16 *)(npc_m + 38);
        if (active_n > 3) active_n = 3;
        for (i = 0; i < active_n && cur_opt_cnt < 3; i++) {
            int nid = *(s32 *)(npc_m + 12 + 8 * i);
            if (nid >= 0 && nid < 5 && (opt_mask & (1u << nid))) {
                int dup = 0;
                for (k = 0; k < cur_opt_cnt; k++) if (cur_opt[k] == nid) dup = 1;
                if (!dup) cur_opt[cur_opt_cnt++] = nid;
            }
        }
        {
            int extra[3] = { -1, -1, -1 };
            int en = FUN_02096958(npc_m, extra);
            for (i = 0; i < en && cur_opt_cnt < 3; i++) {
                int nid = extra[i];
                if (nid >= 0 && nid < 5) {
                    int dup = 0;
                    for (k = 0; k < cur_opt_cnt; k++) if (cur_opt[k] == nid) dup = 1;
                    if (!dup) cur_opt[cur_opt_cnt++] = nid;
                }
            }
        }
    }

    /* 3. Enumerate unlocked partners from save progress bits 36..40 (Ogi 2 vs 3 mutually exclusive) */
    for (i = 0; i < 5; i++) {
        int bit = i + 36;
        if (*(u32 *)(pdata + 0xd4c + (bit / 32) * 4) & (1u << (bit % 32))) {
            if (i == 2 || i == 3) {
                last_ogi = i;
                if (chosen_ogi == -1) {
                    for (j = 0; j < mand_cnt; j++) {
                        if (mandatory[j] == i) { chosen_ogi = i; break; }
                    }
                    if (chosen_ogi == -1) {
                        for (j = 0; j < cur_opt_cnt; j++) {
                            if (cur_opt[j] == i) { chosen_ogi = i; break; }
                        }
                    }
                    if (chosen_ogi >= 0) avail_ids[avail_cnt++] = chosen_ogi;
                }
            } else {
                avail_ids[avail_cnt++] = i;
            }
        }
    }
    if (chosen_ogi == -1 && last_ogi >= 0 && avail_cnt < 5) {
        avail_ids[avail_cnt++] = last_ogi;
    }

    /* Also ensure any mandatory story partner not yet unlocked still appears as locked */
    for (j = 0; j < mand_cnt && avail_cnt < 5; j++) {
        int id = mandatory[j], found = 0;
        for (i = 0; i < avail_cnt; i++) {
            if (avail_ids[i] == id || ((id == 2 || id == 3) && (avail_ids[i] == 2 || avail_ids[i] == 3))) {
                avail_ids[i] = id;
                found = 1;
                break;
            }
        }
        if (!found) avail_ids[avail_cnt++] = id;
    }

    /* Sort ascending by NPC ID (matches retail FUN_overlay_12__021225b0) */
    for (i = 0; i + 1 < avail_cnt; i++) {
        for (j = i + 1; j < avail_cnt; j++) {
            if (avail_ids[j] < avail_ids[i]) {
                int tmp = avail_ids[i]; avail_ids[i] = avail_ids[j]; avail_ids[j] = tmp;
            }
        }
    }

    /* Populate locked + pre-selected state */
    g_inline_shop.party_avail_cnt = avail_cnt;
    for (i = 0; i < avail_cnt; i++) {
        int id = avail_ids[i];
        int is_mand = 0;
        g_inline_shop.party_avail_ids[i] = id;
        for (j = 0; j < mand_cnt; j++) {
            if (mandatory[j] == id) is_mand = 1;
        }
        if (is_mand) {
            g_inline_shop.party_locked[i] = 1u;
            g_inline_shop.party_selected[i] = 1u;
            sel_cnt++;
        } else {
            toggleable++;
        }
    }
    for (i = 0; i < avail_cnt && sel_cnt < 3; i++) {
        int id = avail_ids[i];
        if (g_inline_shop.party_locked[i]) continue;
        for (j = 0; j < cur_opt_cnt; j++) {
            if (cur_opt[j] == id) {
                g_inline_shop.party_selected[i] = 1u;
                sel_cnt++;
                break;
            }
        }
    }
    return (mand_cnt < 3) ? toggleable : 0;
}

static void ishop_commit_party_selection(void) {
    s32 opt_ids[3];
    int opt_cnt = 0;
    int i;
    for (i = 0; i < g_inline_shop.party_avail_cnt && opt_cnt < 3; i++) {
        if (g_inline_shop.party_selected[i] && !g_inline_shop.party_locked[i]) {
            opt_ids[opt_cnt++] = (s32)g_inline_shop.party_avail_ids[i];
        }
    }
    psz_npc_party_apply(opt_ids, opt_cnt);
}

static int ishop_root_count(int mode) {
    if (mode == 0) {
        if (ishop_has_pending_quest()) return 1;
        int n = 2;
        if (ishop_can_select_party()) n++;
        if (*(s32 *)(DAT_0211a3c4 + 8) >= 0) n++;
        return n;
    }
    if (mode == 1) return 4;
    if (mode == 4) return 2;
    return 2;
}

static void ishop_lock_camera(void) {
    u8 *s = (u8 *)DAT_02108c74[4];
    u8 *pl = (u8 *)DAT_02108d04;
    s32 px = 0, py = 0, pz = 0;
    s32 cam_fwd_x = 0, cam_fwd_z = -4096;
    u8 *best_npc = (u8 *)0;
    s32 best_score = 0x7fffffff;
    s32 nx = 0, ny = 0, nz = 0;
    s32 dir_x, dir_z, dir_len;
    s32 right_x, right_z;

    if (!s || !(*(u32 *)(s + 36) & 1u) || !pl) return;
    px = *(s32 *)(pl + 0x9c);
    py = *(s32 *)(pl + 0xa0);
    pz = *(s32 *)(pl + 0xa4);
    g_inline_shop.player_pos[0] = px;
    g_inline_shop.player_pos[1] = py;
    g_inline_shop.player_pos[2] = pz;

    {
        u32 cam_idx = *(u32 *)(s + 100);
        if (cam_idx < 9u) {
            u8 *cam = ((u8 **)(s + 64))[cam_idx];
            if (cam) {
                s32 fx = *(s32 *)(cam + 36) - *(s32 *)(cam + 24);
                s32 fz = *(s32 *)(cam + 44) - *(s32 *)(cam + 32);
                s32 flen = ishop_dist_xz(fx, fz, 0, 0);
                if (flen > 16) {
                    cam_fwd_x = (s32)(((s64)fx * 4096) / flen);
                    cam_fwd_z = (s32)(((s64)fz * 4096) / flen);
                }
            }
        }
    }

    /* Scan active 3D scene buckets for the NPC ModelObject right in front of the player */
    {
        int b;
        for (b = 0; b < 13; b++) {
            u8 *p = *(u8 **)(s + 128 + b * 4);
            int guard = 0;
            while (p && guard++ < 256) {
                if (*(void **)p == (void *)DAT_020f8e08 && (*(u32 *)(p + 24) & 1u) != 0u) {
                    s32 ox = *(s32 *)(p + 108);
                    s32 oy = *(s32 *)(p + 112);
                    s32 oz = *(s32 *)(p + 116);
                    if (!(ox == 0 && oy == 0 && oz == 0)) {
                        s32 d = ishop_dist_xz(ox, oz, px, pz);
                        s32 dy = ishop_abs32(oy - py);
                        if (d >= 1600 && d <= 32768 && dy < 8192 && b != 2) {
                            int has_anm = (*(void **)(p + 204) != (void *)0) ? 1 : 0;
                            s64 dot = ((s64)(ox - px) * (s64)cam_fwd_x + (s64)(oz - pz) * (s64)cam_fwd_z) >> 12;
                            s32 score = d;
                            if (b == 4) score = (score * 65) / 100;
                            if (has_anm) score = (score * 80) / 100;
                            if (dot > 0) score = (score * 75) / 100;
                            if (score < best_score) {
                                best_score = score;
                                best_npc = p;
                                nx = ox;
                                ny = oy;
                                nz = oz;
                            }
                        }
                    }
                }
                p = *(u8 **)(p + 12);
            }
        }
    }

    if (best_npc) {
        s32 p_dx = px - nx;
        s32 p_dz = pz - nz;
        s32 p_len = ishop_dist_xz(p_dx, p_dz, 0, 0);
        s32 f_x = *(s32 *)(best_npc + 144 + 6 * 4);
        s32 f_z = *(s32 *)(best_npc + 144 + 8 * 4);
        s32 f_len = ishop_dist_xz(f_x, f_z, 0, 0);
        g_inline_shop.npc_obj = best_npc;
        g_inline_shop.npc_pos[0] = nx;
        g_inline_shop.npc_pos[1] = ny;
        g_inline_shop.npc_pos[2] = nz;
        if (f_len > 1024 && p_len > 256) {
            s64 dp = (s64)f_x * (s64)p_dx + (s64)f_z * (s64)p_dz;
            if (dp >= 0) {
                dir_x = (s32)(((s64)f_x * 4096) / f_len);
                dir_z = (s32)(((s64)f_z * 4096) / f_len);
                dir_len = p_len;
            } else {
                dir_x = (s32)(((s64)p_dx * 4096) / p_len);
                dir_z = (s32)(((s64)p_dz * 4096) / p_len);
                dir_len = p_len;
            }
        } else if (p_len >= 256) {
            dir_x = (s32)(((s64)p_dx * 4096) / p_len);
            dir_z = (s32)(((s64)p_dz * 4096) / p_len);
            dir_len = p_len;
        } else {
            dir_x = -cam_fwd_x;
            dir_z = -cam_fwd_z;
            dir_len = 4096;
        }
        g_inline_shop.hide_radius = (dir_len * 58) / 100;
        if (g_inline_shop.hide_radius > 5400) g_inline_shop.hide_radius = 5400;
        if (g_inline_shop.hide_radius < 2400) g_inline_shop.hide_radius = 2400;
    } else {
        g_inline_shop.npc_obj = (u8 *)0;
        nx = px + (s32)(((s64)cam_fwd_x * 9000) >> 12);
        ny = py;
        nz = pz + (s32)(((s64)cam_fwd_z * 9000) >> 12);
        g_inline_shop.npc_pos[0] = nx;
        g_inline_shop.npc_pos[1] = ny;
        g_inline_shop.npc_pos[2] = nz;
        dir_x = -cam_fwd_x;
        dir_z = -cam_fwd_z;
        g_inline_shop.hide_radius = 4800;
    }

    right_x = dir_z;
    right_z = -dir_x;

    g_inline_shop.shop_tgt[0] = nx - (s32)(((s64)right_x * 3200) >> 12);
    g_inline_shop.shop_tgt[1] = ny + 5000;
    g_inline_shop.shop_tgt[2] = nz - (s32)(((s64)right_z * 3200) >> 12);

    g_inline_shop.shop_eye[0] = nx + (s32)(((s64)dir_x * 13200) >> 12) - (s32)(((s64)right_x * 2000) >> 12);
    g_inline_shop.shop_eye[1] = ny + 6400;
    g_inline_shop.shop_eye[2] = nz + (s32)(((s64)dir_z * 13200) >> 12) - (s32)(((s64)right_z * 2000) >> 12);

    g_inline_shop.shop_up[0] = 0;
    g_inline_shop.shop_up[1] = 4096;
    g_inline_shop.shop_up[2] = 0;
    g_inline_shop.cam_locked = 1;
}

static void ishop_rebuild_sell_lists(void) {
    u8 *sm = (u8 *)FUN_02086e3c();
    int i, t;
    for (t = 0; t < 4; t++) g_inline_shop.sell_counts[t] = 0;
    if (!sm || FUN_02087138(sm) == 0) return;

    {
        int cap = (int)*(s16 *)(sm + 24);
        int eq_w = FUN_020b077c(sm);
        int eq_a = FUN_020b07f4(sm);
        int eq_m = FUN_020b086c(sm);
        int eq_u[4];
        int k;
        for (k = 0; k < 4; k++) eq_u[k] = FUN_020b08e4((u32)(unsigned long)sm, (u32)k);
        if (cap > 40) cap = 40;

        for (i = 0; i < cap; i++) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, i);
            if (!it || FUN_0203a1fc(it) != 0) continue;
            t = (int)it[0];
            if (t < 0 || t >= 4) t = 3;
            {
                int idx = g_inline_shop.sell_counts[t];
                if (idx >= 40) continue;
                int eq = (i == eq_w || i == eq_a || i == eq_m);
                if (!eq && t == 2) {
                    for (k = 0; k < 4; k++) {
                        if (i == eq_u[k]) { eq = 1; break; }
                    }
                }
                g_inline_shop.sell_slots[t][idx]    = i;
                g_inline_shop.sell_prices[t][idx]   = FUN_overlay_12__021344f8((u32)(unsigned long)it);
                g_inline_shop.sell_equipped[t][idx] = (u8)(eq ? 1u : 0u);
                g_inline_shop.sell_counts[t]        = idx + 1;
            }
        }
    }
    for (t = 0; t < 4; t++) {
        int c = g_inline_shop.sell_counts[t];
        if (c <= 0) { g_inline_shop.sell_sel[t] = 0; g_inline_shop.sell_top[t] = 0; }
        else if (g_inline_shop.sell_sel[t] >= c) g_inline_shop.sell_sel[t] = c - 1;
    }
}

/* ---- Mode 4: Custom Shop helpers (Element Boost & Fortify Weapon) ---- */
static void ishop_rebuild_custom_weapons(void) {
    u8 *sm = (u8 *)FUN_02086e3c();
    g_inline_shop.custom_weap_cnt = 0;
    if (!sm || FUN_02087138(sm) == 0) return;

    {
        int cap = (int)*(s16 *)(sm + 24);
        int eq_w = FUN_020b077c(sm);
        int i;
        if (cap > 40) cap = 40;
        for (i = 0; i < cap; i++) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, i);
            int elig;
            s32 fee;
            if (!it || FUN_0203a1fc(it) != 0) continue;
            if (g_inline_shop.custom_op == 0) {
                elig = FUN_overlay_12__02126ea8((void *)0, it);
                fee  = elig ? FUN_overlay_12__02126cfc((void *)0, it) : 0;
            } else {
                elig = FUN_overlay_12__02127948((void *)0, it);
                fee  = elig ? FUN_overlay_12__021277f4((void *)0, it) : 0;
            }
            if (elig && g_inline_shop.custom_weap_cnt < 40) {
                int idx = g_inline_shop.custom_weap_cnt++;
                g_inline_shop.custom_weap_slots[idx] = i;
                g_inline_shop.custom_weap_fees[idx]  = fee;
                g_inline_shop.custom_weap_eq[idx]    = (u8)((i == eq_w) ? 1u : 0u);
            }
        }
    }
    if (g_inline_shop.custom_weap_cnt <= 0) g_inline_shop.custom_weap_sel = 0;
    else if (g_inline_shop.custom_weap_sel >= g_inline_shop.custom_weap_cnt) {
        g_inline_shop.custom_weap_sel = g_inline_shop.custom_weap_cnt - 1;
    }
}

static void ishop_rebuild_custom_mats(void) {
    u8 *sm = (u8 *)FUN_02086e3c();
    g_inline_shop.custom_mat_cnt = 0;
    if (!sm || FUN_02087138(sm) == 0) return;

    {
        int cap = (int)*(s16 *)(sm + 24);
        int i;
        if (cap > 40) cap = 40;
        for (i = 0; i < cap; i++) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, i);
            int eff;
            if (!it || FUN_0203a1fc(it) != 0) continue;
            if (!FUN_02084900(it) || FUN_020849d4(it) <= 0) continue;
            eff = FUN_overlay_12__02134ae8(it);
            if (eff > 0 && g_inline_shop.custom_mat_cnt < 40) {
                int idx = g_inline_shop.custom_mat_cnt++;
                g_inline_shop.custom_mat_slots[idx]   = i;
                g_inline_shop.custom_mat_effects[idx] = eff;
            }
        }
    }
    if (g_inline_shop.custom_mat_cnt <= 0) g_inline_shop.custom_mat_sel = 0;
    else if (g_inline_shop.custom_mat_sel >= g_inline_shop.custom_mat_cnt) {
        g_inline_shop.custom_mat_sel = g_inline_shop.custom_mat_cnt - 1;
    }
}

/* ---- Mode 1: Item Storage helpers (Personal Trunk & Joint Trunk) ---- */
static u8 *ishop_storage_src(u8 *sm, int op, int *out_cap) {
    if (op == 0 || op == 2) {
        if (out_cap) *out_cap = (int)*(s16 *)(sm + 24);
        return sm + 16; /* Bag */
    }
    if (op == 1) {
        if (out_cap) *out_cap = (int)*(s16 *)(sm + 36);
        return sm + 28; /* Personal Trunk */
    }
    if (out_cap) *out_cap = (int)*(s16 *)(sm + 48);
    return sm + 40;     /* Joint Trunk */
}

static u8 *ishop_storage_dst(u8 *sm, int op, int *out_cap) {
    if (op == 0) {
        if (out_cap) *out_cap = (int)*(s16 *)(sm + 36);
        return sm + 28; /* Personal Trunk */
    }
    if (op == 2) {
        if (out_cap) *out_cap = (int)*(s16 *)(sm + 48);
        return sm + 40; /* Joint Trunk */
    }
    if (out_cap) *out_cap = (int)*(s16 *)(sm + 24);
    return sm + 16;     /* Bag */
}

static void ishop_rebuild_storage_lists(void) {
    u8 *sm = (u8 *)FUN_02086e3c();
    int t, i, cap = 0;
    for (t = 0; t < 4; t++) g_inline_shop.storage_counts[t] = 0;
    if (!sm || FUN_02087138(sm) == 0) return;

    {
        int is_dep = (g_inline_shop.storage_op == 0 || g_inline_shop.storage_op == 2);
        u8 *src = ishop_storage_src(sm, g_inline_shop.storage_op, &cap);
        int eq_w = is_dep ? FUN_020b077c(sm) : -1;
        int eq_a = is_dep ? FUN_020b07f4(sm) : -1;
        int eq_m = is_dep ? FUN_020b086c(sm) : -1;
        int eq_u[4];
        int k;
        for (k = 0; k < 4; k++) eq_u[k] = is_dep ? FUN_020b08e4((u32)(unsigned long)sm, (u32)k) : -1;
        if (cap > 100) cap = 100;

        for (i = 0; i < cap; i++) {
            u8 *it = (u8 *)FUN_020b00ac(src, i);
            if (!it || FUN_0203a1fc(it) != 0) continue;
            t = (int)it[0];
            if (t < 0 || t >= 4) t = 3;
            {
                int idx = g_inline_shop.storage_counts[t];
                if (idx >= 100) continue;
                int eq = (is_dep && (i == eq_w || i == eq_a || i == eq_m));
                if (is_dep && !eq && t == 2) {
                    for (k = 0; k < 4; k++) {
                        if (i == eq_u[k]) { eq = 1; break; }
                    }
                }
                g_inline_shop.storage_slots[t][idx]    = i;
                g_inline_shop.storage_equipped[t][idx] = (u8)(eq ? 1u : 0u);
                g_inline_shop.storage_counts[t]        = idx + 1;
            }
        }
    }
    for (t = 0; t < 4; t++) {
        int c = g_inline_shop.storage_counts[t];
        if (c <= 0) g_inline_shop.storage_sel[t] = 0;
        else if (g_inline_shop.storage_sel[t] >= c) g_inline_shop.storage_sel[t] = c - 1;
    }
}

static int ishop_pick_storage_tab(int prefer_unequipped) {
    int t, i;
    if (prefer_unequipped) {
        for (t = 0; t < 4; t++) {
            int c = g_inline_shop.storage_counts[t];
            for (i = 0; i < c; i++) {
                if (!g_inline_shop.storage_equipped[t][i]) return t;
            }
        }
    }
    for (t = 0; t < 4; t++) {
        if (g_inline_shop.storage_counts[t] > 0) return t;
    }
    return 0;
}

static int ishop_pick_sell_tab(void) {
    int t, i;
    for (t = 0; t < 4; t++) {
        int c = g_inline_shop.sell_counts[t];
        for (i = 0; i < c; i++) {
            if (!g_inline_shop.sell_equipped[t][i] && g_inline_shop.sell_prices[t][i] > 0) return t;
        }
    }
    for (t = 0; t < 4; t++) {
        if (g_inline_shop.sell_counts[t] > 0) return t;
    }
    return 0;
}

static void ishop_format_tab_count(char *dst, int cap, const char *short_name, int count) {
    int p = shop_append_str(dst, cap, 0, short_name);
    p = shop_append_str(dst, cap, p, "(");
    p = shop_append_int(dst, cap, p, count);
    shop_append_str(dst, cap, p, ")");
}

/* ---- Mode 0: Guild Quest Counter helpers ---- */
typedef struct {
    const u8 *rows;
    s32       count;
} InlineQuestList;

typedef struct {
    InlineQuestList lists[3];
} InlineQuestOwner;

/* ---- Multiplayer Eternal Tower (#84) overrides ----
 * 1) Keep quest_text_single.bin (qm+60) open in Multi-Play so Eternal Tower (qid=21100)
 *    title & description always resolve in both Quest Counter and Field HUD.
 * 2) Guard id -= 120000 with id >= 120000 in FUN_020a14c4 & FUN_overlay_12__0212d3b8 so
 *    qid=21100 matches DAT_020f4c4c[14] cleanly in both Single-Play and Multi-Play. */
extern int  FUN_0208ef48(void *, const void *, int);
extern const char DAT_020f6cac[];
extern const char DAT_020f6cd0[];
extern const char DAT_020f6cf4[];
extern u8   DAT_020f4c4c[];
extern int  FUN_overlay_12__0212d394(void *, int, int);

void FUN_02032018(void *sp, int both) {
    char *s = (char *)sp;
    void *m = FUN_0208f068();
    if (m != 0) {
        if (FUN_02084bf8(DAT_0211a51c)) {
            *(int *)(s + 56) = FUN_0208ef48(m, DAT_020f6cac, 2);
            *(int *)(s + 60) = FUN_0208ef48(m, DAT_020f6cd0, 3); /* always keep single text open for MP Tower (#84) */
        } else {
            *(int *)(s + 60) = FUN_0208ef48(m, DAT_020f6cd0, 3);
            if (both) {
                *(int *)(s + 56) = FUN_0208ef48(m, DAT_020f6cac, 2);
            }
        }
        *(int *)(s + 72) = FUN_0208ef48(m, DAT_020f6cf4, 15);
    }
}

void FUN_020a14c4(char *s, int id, int category) {
    int i;
    if (category < 0 || category > 2) return;
    if (FUN_02084bf8(DAT_0211a51c) && id >= 120000) id -= 120000;
    for (i = 0; i < 29; i++) {
        if (id == ((const s16 *)DAT_020f4c4c)[i]) {
            s16 *p = (s16 *)(s + 14 + 58 * category);
            if (p[i] < 9999) p[i]++;
            return;
        }
    }
}

int FUN_overlay_12__0212d3b8(void *p, int id, int category) {
    int i;
    if (FUN_02084bf8(DAT_0211a51c) && id >= 120000) id -= 120000;
    for (i = 0; i < 29; i++) {
        if (id == ((const s16 *)DAT_020f4c4c)[i]) {
            return FUN_overlay_12__0212d394(p, i, category);
        }
    }
    return 0;
}

static void ishop_rebuild_quest_list(void) {
    u8 *sm = (u8 *)FUN_02086e3c();
    u8 *qm = (u8 *)FUN_02031a74();
    const InlineQuestOwner *owner;
    u8 *progress;
    s32 story_lv;
    u8 *save_rec;
    int diff = g_inline_shop.quest_diff;

    g_inline_shop.quest_cnt = 0;
    if (!sm || FUN_02087138(sm) == 0 || !qm) return;

    {
        u8 *sv = (u8 *)FUN_020a0ce8();
        int dcnt = 1;
        /* Retail ov012 difficulty unlock check (FUN_overlay_12__021206e0):
         * - Single-Play: character progress bits 41 (Hard) and 42 (Super Hard)
         * - Multi-Play:  party unlocked flags OR level >= 30 (Hard) / >= 60 (Super Hard) */
        if (!FUN_02084be8(DAT_0211a51c) && !FUN_02086150(0)) {
            u8 *p0 = (u8 *)FUN_020870c4(sm);
            u8 lv = p0 ? p0[86] : 1u;
            if (lv >= 30u || FUN_overlay_12__021204e4(p0 + 3368, 41)) {
                dcnt = 2;
                if (lv >= 60u || FUN_overlay_12__021204e4(p0 + 3368, 42)) dcnt = 3;
            }
        } else if (FUN_overlay_12__021206e0((void *)0, 1)) {
            dcnt = 2;
            if (FUN_overlay_12__021206e0((void *)0, 2)) dcnt = 3;
        }
        g_inline_shop.quest_diff_cnt = dcnt;
        if (diff >= dcnt) { diff = 0; g_inline_shop.quest_diff = 0; }
        save_rec = sv ? (sv + 404) : (u8 *)0;
    }

    owner = (const InlineQuestOwner *)FUN_02031c98(qm);
    if (!owner) return;

    progress = (u8 *)FUN_020870c4(sm) + 3368;
    story_lv = *(s32 *)(progress + 16);

    if (g_inline_shop.quest_mode == 0) {
        /* Story Missions (cat = 1, Story mode only) */
        if (!FUN_02084bf8(DAT_0211a51c) && owner->lists[1].rows) {
            int i, n = owner->lists[1].count;
            for (i = 0; i < n && g_inline_shop.quest_cnt < 48; i++) {
                const u8 *row = owner->lists[1].rows + i * 56;
                s16 lo = *(const s16 *)(row + 40);
                s16 hi = *(const s16 *)(row + 42);
                if (story_lv >= lo && story_lv <= hi) {
                    InlineQuestEntry *e = &g_inline_shop.quests[g_inline_shop.quest_cnt++];
                    const u8 *dinfo = (const u8 *)FUN_020942dc((void *)row, diff);
                    e->id = *(const s32 *)(row + 36);
                    e->cat = 1;
                    e->title_idx = (s8)row[50];
                    e->desc_idx = (s8)row[51];
                    e->stars = (u8)((dinfo && dinfo[9] >= 1 && dinfo[9] <= 7) ? dinfo[9] : 1u);
                    e->cleared = 0u;
                    e->row_ptr = row;
                }
            }
        }
        /* Side Quests (cat = 2) */
        if (owner->lists[2].rows) {
            int i, n = owner->lists[2].count;
            for (i = 0; i < n && g_inline_shop.quest_cnt < 48; i++) {
                const u8 *row = owner->lists[2].rows + i * 56;
                s16 lo = *(const s16 *)(row + 40);
                s16 hi = *(const s16 *)(row + 42);
                int lv_ok = ((lo == -1 && hi == -1) || (story_lv >= lo && story_lv <= hi));
                if (lv_ok && FUN_overlay_12__021204e4(progress, (int)(s8)row[44])) {
                    InlineQuestEntry *e = &g_inline_shop.quests[g_inline_shop.quest_cnt++];
                    const u8 *dinfo = (const u8 *)FUN_020942dc((void *)row, diff);
                    e->id = *(const s32 *)(row + 36);
                    e->cat = 2;
                    e->title_idx = (s8)row[50];
                    e->desc_idx = (s8)row[51];
                    e->stars = (u8)((dinfo && dinfo[9] >= 1 && dinfo[9] <= 7) ? dinfo[9] : 1u);
                    e->cleared = (u8)((save_rec && FUN_overlay_12__0212d3b8(save_rec, e->id, diff) != 0) ? 1u : 0u);
                    e->row_ptr = row;
                }
            }
        }
        /* Multiplayer Eternal Tower (#84): expose qid=21100 from quest_counter_single.rel
         * in Multi-Play whenever Dark Shrine (progress bit 49) or post-story (story_lv >= 8000) is reached. */
        if (FUN_02084bf8(DAT_0211a51c) && g_inline_shop.quest_cnt < 48) {
            const InlineQuestOwner *single_owner = ((const InlineQuestOwner **)(qm + 12))[1];
            if (single_owner && single_owner->lists[2].rows) {
                int i, n = single_owner->lists[2].count;
                for (i = 0; i < n && g_inline_shop.quest_cnt < 48; i++) {
                    const u8 *row = single_owner->lists[2].rows + i * 56;
                    s32 qid = *(const s32 *)(row + 36);
                    if (qid != 21100) continue;
                    if (FUN_overlay_12__021204e4(progress, 49) || story_lv >= 8000) {
                        InlineQuestEntry *e = &g_inline_shop.quests[g_inline_shop.quest_cnt++];
                        const u8 *dinfo = (const u8 *)FUN_020942dc((void *)row, diff);
                        e->id = qid;
                        e->cat = 2;
                        e->title_idx = (s8)row[50];
                        e->desc_idx = (s8)row[51];
                        e->stars = (u8)((dinfo && dinfo[9] >= 1 && dinfo[9] <= 7) ? dinfo[9] : 3u);
                        e->cleared = (u8)((save_rec && FUN_overlay_12__0212d3b8(save_rec, qid, diff) != 0) ? 1u : 0u);
                        e->row_ptr = row;
                    }
                    break;
                }
            }
        }
    } else {
        /* Free Field (cat = 0) */
        if (owner->lists[0].rows) {
            int i, n = owner->lists[0].count;
            for (i = 0; i < n && g_inline_shop.quest_cnt < 48; i++) {
                const u8 *row = owner->lists[0].rows + i * 56;
                s32 qid = *(const s32 *)(row + 36);
                if (FUN_overlay_12__02120600((void *)0, qid) ||
                    FUN_overlay_12__021204e4(progress, (int)(s8)row[44])) {
                    InlineQuestEntry *e = &g_inline_shop.quests[g_inline_shop.quest_cnt++];
                    const u8 *dinfo = (const u8 *)FUN_020942dc((void *)row, diff);
                    e->id = qid;
                    e->cat = 0;
                    e->title_idx = (s8)row[50];
                    e->desc_idx = (s8)row[51];
                    e->stars = (u8)((dinfo && dinfo[9] >= 1 && dinfo[9] <= 7) ? dinfo[9] : 1u);
                    e->cleared = 0u;
                    e->row_ptr = row;
                }
            }
        }
    }

    if (g_inline_shop.quest_cnt <= 0) g_inline_shop.quest_sel = 0;
    else if (g_inline_shop.quest_sel >= g_inline_shop.quest_cnt) {
        g_inline_shop.quest_sel = g_inline_shop.quest_cnt - 1;
    }
}

/* ---- Mode 6: Sewer Enemy Collector helpers (17 Enemy Parts -> Rare Weapons) ---- */
static void ishop_rebuild_enemy_list(void) {
    u8 *sm = (u8 *)FUN_02086e3c();
    int i;
    g_inline_shop.enemy_cnt = 0;
    if (!sm || FUN_02087138(sm) == 0) return;

    for (i = 0; i < 17; i++) {
        u8 part_key[4];
        int slot;
        FUN_overlay_12__02135f68(part_key, (u32)i);
        slot = FUN_020b04f4(sm + 16, part_key);
        if (slot != -1) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, slot);
            if (it && FUN_020849d4(it) > 0) {
                const u8 *tbl = DAT_overlay_12__0213bec0 + i * 8;
                InlineEnemyEntry *e = &g_inline_shop.enemies[g_inline_shop.enemy_cnt++];
                e->recipe_idx = i;
                e->bag_slot   = slot;
                e->out_head[0] = tbl[0];
                e->out_head[1] = tbl[1];
                e->out_head[2] = tbl[2];
                e->out_head[3] = tbl[3];
                e->price      = *(const s32 *)(tbl + 4);
            }
        }
    }
    if (g_inline_shop.enemy_cnt <= 0) g_inline_shop.enemy_sel = 0;
    else if (g_inline_shop.enemy_sel >= g_inline_shop.enemy_cnt) {
        g_inline_shop.enemy_sel = g_inline_shop.enemy_cnt - 1;
    }
}

void psz_inline_shop_force_reset(void) {
    if (g_inline_shop.phase != INLINE_SHOP_CLOSED || g_inline_shop.catalog_ready != 0) {
        FUN_overlay_12__02134810();
    }
    if (g_inline_shop.quest_loaded_by_us) {
        FUN_02031ee4(FUN_02031a74());
    }
    shop_zero_bytes(&g_inline_shop, (u32)sizeof(g_inline_shop));
}

int psz_inline_shop_cam_active(void) {
    return (g_inline_shop.phase != INLINE_SHOP_CLOSED) ? 1 : 0;
}

static void ishop_start_catalog(u32 catalog_kind) {
    FUN_overlay_12__02134810();
    g_inline_shop.catalog_ready = 0;
    g_inline_shop.load_ticks = 0;
    g_inline_shop.buy_sel = 0;
    g_inline_shop.buy_top = 0;
    FUN_overlay_12__02134784(catalog_kind);
}

static void psz_inline_shop_open(int mode, u32 *trigger_self, int is_pre_gs8) {
    int needs_catalog = (mode == 2 || mode == 3 || mode == 5 || mode == 7 || mode == 8);
    u32 catalog_kind = 3u;
    if (mode == 2) catalog_kind = 0u;       /* Weapon & Armor Shop: tab 0 = Weapons (shop1.narc) */
    else if (mode == 3) catalog_kind = 3u;  /* Item Shop (shop4.narc) */
    else if (mode == 5) catalog_kind = 4u;  /* Photon Collector in Sewer (shop5.narc) */
    else if (mode == 7) catalog_kind = 5u;  /* Rare Weapon Shop (shop6.narc) */
    else if (mode == 8) catalog_kind = 6u;  /* Rare Armor Shop (shop7.narc) */

    FUN_overlay_12__02134810();
    if (g_inline_shop.quest_loaded_by_us) {
        FUN_02031ee4(FUN_02031a74());
    }
    shop_zero_bytes(&g_inline_shop, (u32)sizeof(g_inline_shop));

    g_inline_shop.phase = is_pre_gs8 ? INLINE_SHOP_PRE_GS8 : INLINE_SHOP_ENTERING;
    g_inline_shop.mode = mode;
    g_inline_shop.trigger_self = trigger_self;
    g_inline_shop.blend_prev = 0;
    g_inline_shop.blend_curr = 0;
    g_inline_shop.catalog_ready = (is_pre_gs8 || !needs_catalog) ? 3 : 0;

    /* Close any open HUD / NPC talk overlay cleanly */
    {
        s32 *hm = (s32 *)FUN_02072af0();
        if (hm && hm[2] != 0) FUN_02072c20(hm, 0, 1);
    }

    ishop_lock_camera();
    if (!is_pre_gs8) {
        if (needs_catalog) {
            if (DAT_0211a624 && !*(void **)(DAT_0211a624 + 4)) {
                FUN_0209dfb8(DAT_0211a624);
            }
            FUN_overlay_12__02134784(catalog_kind);
        } else if (mode == 0) {
            u8 *qm = (u8 *)FUN_02031a74();
            if (qm && *(void **)(qm + 12) == (void *)0) {
                FUN_02031e88(qm);
                g_inline_shop.quest_loaded_by_us = 1;
            }
        } else if (mode == 1) {
            /* Ensure Joint Trunk (blocks 2/3) is loaded from psz_save.sav before browsing */
            psz_ensure_joint_trunk_loaded();
        } else if (mode == 6) {
            ishop_rebuild_enemy_list();
        }
        FUN_020c193c(0u, 0u, 0, 0u, -1);
    }
}

static void ishop_begin_exit(void) {
    /* Retail ov012 auto-saves both Personal & Joint Trunk when leaving Item Storage after edits */
    if (g_inline_shop.mode == 1 && g_inline_shop.storage_dirty) {
        u8 *sm = (u8 *)FUN_02086e3c();
        if (sm && FUN_02087138(sm) != 0 && *(s32 *)(sm + 52) == 0) {
            FUN_02087254(sm);
        }
        g_inline_shop.storage_dirty = 0;
    }
    g_inline_shop.dlg_mode = 0;
    g_inline_shop.dlg_action = IDLG_ACT_NONE;
    g_inline_shop.toast_ticks = 0;
    g_inline_shop.phase = INLINE_SHOP_EXITING;
    FUN_020c193c(0u, 1u, 0, 0u, -1);
}

static void ishop_fill_detail(PszShopUiState *out, u8 *ent, s32 price, int is_buy, int currency_type, u8 *sm, void *stat_ctx) {
    char nbuf[32];
    const char *desc;
    int rar = shop_item_rarity(ent);
    s32 have = 0;

    nbuf[0] = '\0';
    if (FUN_0209ca8c(nbuf, ent) == 1) {
        shop_copy_clean(out->sel_name, (int)sizeof(out->sel_name), nbuf);
    }
    desc = (const char *)FUN_0209e0b0(ent);
    shop_copy_clean(out->sel_desc, (int)sizeof(out->sel_desc), desc ? desc : "");

    out->sel_price = price;
    out->sel_category = (s32)ent[0];
    out->sel_rarity = rar;
    if (currency_type == 2) {
        out->sel_can_act = 1;
    } else if (is_buy && price > 0) {
        out->sel_can_act = (currency_type == 1) ? ((out->photon_drops >= price) ? 1 : 0)
                                                : ((out->meseta >= price) ? 1 : 0);
    } else {
        out->sel_can_act = (price > 0) ? 1 : 0;
    }

    {
        int p = 0;
        p = shop_append_str(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, shop_item_cat_name(ent));
        p = shop_append_str(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, "  R");
        shop_append_int(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, rar);
    }

    if (sm && FUN_02087138(sm) != 0) {
        int inv_n = (int)*(s16 *)(sm + 24);
        int k;
        for (k = 0; k < inv_n; k++) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, k);
            if (it && FUN_0203a1fc(it) == 0 &&
                it[0] == ent[0] && it[1] == ent[1] && it[2] == ent[2] && it[3] == ent[3]) {
                have += FUN_02084900(it) ? FUN_020849d4(it) : 1;
            }
        }
    }
    out->sel_have_qty = have;

    {
        u8 eq_weap[16], eq_arm[16];
        if (stat_ctx && sm && FUN_02087138(sm) != 0) {
            FUN_02039534(eq_weap, FUN_020b07b0(sm));
            FUN_02039534(eq_arm,  FUN_020b0828(sm));
        }
        if (ent[0] == 0u) {
            u8 *wd = (u8 *)FUN_02084568(ent);
            if (stat_ctx) {
                s32 b_atp = FUN_020b5b64(stat_ctx, eq_weap, -1);
                s32 n_atp = FUN_020b5b64(stat_ctx, ent, -1);
                s32 b_ata = FUN_020b5d54(stat_ctx, eq_weap, -1);
                s32 n_ata = FUN_020b5d54(stat_ctx, ent, -1);
                s32 b_mst = FUN_020b5c64(stat_ctx, eq_weap, -1);
                s32 n_mst = FUN_020b5c64(stat_ctx, ent, -1);
                shop_add_stat_cmp(out, "ATP", n_atp, n_atp - b_atp);
                shop_add_stat_cmp(out, "ATA", n_ata, n_ata - b_ata);
                if (n_mst != b_mst || n_mst > 0) shop_add_stat_cmp(out, "MST", n_mst, n_mst - b_mst);
            }
            if (wd && wd[7] > 0u) {
                char lvbuf[16];
                int p = shop_append_str(lvbuf, (int)sizeof(lvbuf), 0, "Lv ");
                shop_append_int(lvbuf, (int)sizeof(lvbuf), p, (s32)wd[7]);
                shop_add_stat(out, "Required", lvbuf, 0);
            }
        } else if (ent[0] == 1u) {
            u8 *ad = (u8 *)FUN_020845a8(ent);
            if (stat_ctx) {
                s32 b_dfp = FUN_020b5e54(stat_ctx, eq_arm, -1);
                s32 n_dfp = FUN_020b5e54(stat_ctx, ent, -1);
                s32 b_evp = FUN_020b5f5c(stat_ctx, eq_arm, -1);
                s32 n_evp = FUN_020b5f5c(stat_ctx, ent, -1);
                shop_add_stat_cmp(out, "DFP", n_dfp, n_dfp - b_dfp);
                shop_add_stat_cmp(out, "EVP", n_evp, n_evp - b_evp);
            }
            {
                s32 slots = (s32)((*(u32 *)(ent + 4) >> 22) & 7u);
                if (slots <= 4) {
                    char sbuf[16];
                    shop_append_int(sbuf, (int)sizeof(sbuf), 0, slots);
                    shop_add_stat(out, "Slots", sbuf, 0);
                }
            }
            if (ad && ad[13] > 0u) {
                char lvbuf[16];
                int p = shop_append_str(lvbuf, (int)sizeof(lvbuf), 0, "Lv ");
                shop_append_int(lvbuf, (int)sizeof(lvbuf), p, (s32)ad[13]);
                shop_add_stat(out, "Required", lvbuf, 0);
            }
        } else if (ent[0] == 2u) {
            if (stat_ctx) {
                s32 b_atp = FUN_020b5b64(stat_ctx, eq_weap, -1);
                s32 n_atp = FUN_020b5b64(stat_ctx, ent, 0);
                s32 b_dfp = FUN_020b5e54(stat_ctx, eq_arm, -1);
                s32 n_dfp = FUN_020b5e54(stat_ctx, ent, 0);
                s32 b_evp = FUN_020b5f5c(stat_ctx, eq_arm, -1);
                s32 n_evp = FUN_020b5f5c(stat_ctx, ent, 0);
                s32 b_mst = FUN_020b5c64(stat_ctx, eq_weap, -1);
                s32 n_mst = FUN_020b5c64(stat_ctx, ent, 0);
                if (n_atp != b_atp) shop_add_stat_cmp(out, "ATP", n_atp, n_atp - b_atp);
                if (n_dfp != b_dfp) shop_add_stat_cmp(out, "DFP", n_dfp, n_dfp - b_dfp);
                if (n_evp != b_evp) shop_add_stat_cmp(out, "EVP", n_evp, n_evp - b_evp);
                if (n_mst != b_mst) shop_add_stat_cmp(out, "MST", n_mst, n_mst - b_mst);
            }
        }
        {
            char hbuf[16];
            shop_append_int(hbuf, (int)sizeof(hbuf), 0, have);
            shop_add_stat(out, "In Pack", hbuf, 0);
        }
        if (price > 0) {
            char pbuf[20];
            int p = shop_append_int(pbuf, (int)sizeof(pbuf), 0, price);
            shop_append_str(pbuf, (int)sizeof(pbuf), p, (currency_type == 1) ? " PD" : " M");
            shop_add_stat(out, is_buy ? "Price" : "Sell Value", pbuf, 0);
        }
    }
}

static void ishop_show_info(const char *msg) {
    g_inline_shop.dlg_mode = 1;
    g_inline_shop.dlg_action = IDLG_ACT_NONE;
    shop_copy_clean(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), msg);
    FUN_020c193c(0u, 1u, 0, 0u, -1);
}

void psz_inline_shop_tick(void) {
    static const char *const kAttrNames[4] = { "Native", "Beast", "Machine", "Dark" };
    static const char *const kDiffNames[3] = { "Normal", "Hard", "Super Hard" };

    /* Unlock trigger cooldown even after facility finishes closing */
    if (g_inline_shop.phase == INLINE_SHOP_CLOSED) {
        if (g_inline_shop.exit_cooldown > 0) {
            g_inline_shop.exit_cooldown--;
            if (g_inline_shop.exit_cooldown == 0 && g_inline_shop.trigger_self) {
                g_inline_shop.trigger_self[18] = 0u;
                g_inline_shop.trigger_self = (u32 *)0;
            }
        }
        return;
    }

    if (!g_inline_shop.cam_locked) ishop_lock_camera();
    if (g_inline_shop.toast_ticks > 0) g_inline_shop.toast_ticks--;

    /* Advance async shop catalog load */
    if (g_inline_shop.catalog_ready == 0) {
        u32 st = FUN_overlay_12__02134214();
        g_inline_shop.load_ticks++;
        if (st == 2u) {
            g_inline_shop.catalog_ready = 1;
        } else if (st == 0u || g_inline_shop.load_ticks > 120) {
            g_inline_shop.catalog_ready = 2;
        }
    }

    g_inline_shop.blend_prev = g_inline_shop.blend_curr;

    /* Phase 6: Smooth camera glide + invisible player BEFORE entering GS == 8 (Title Collector mode 9) */
    if (g_inline_shop.phase == INLINE_SHOP_PRE_GS8) {
        g_inline_shop.blend_curr += 380;
        if (g_inline_shop.blend_curr >= 4096) {
            g_inline_shop.blend_curr = 4096;
            g_inline_shop.pre_gs8_hold++;
            if (g_inline_shop.pre_gs8_hold == 3) {
                FUN_02033418(DAT_02108c68, 3, g_inline_shop.mode);
            }
        }
        return;
    }

    /* Phase 1: Smooth camera glide in front of NPC */
    if (g_inline_shop.phase == INLINE_SHOP_ENTERING) {
        g_inline_shop.blend_curr += 360; /* ~11-12 30Hz ticks (~0.38s) */
        if (g_inline_shop.blend_curr >= 4096) {
            g_inline_shop.blend_curr = 4096;
            if (g_inline_shop.catalog_ready != 0) {
                if (g_inline_shop.mode == 5) {
                    g_inline_shop.phase = INLINE_SHOP_BUY;
                } else if (g_inline_shop.mode == 6) {
                    ishop_rebuild_enemy_list();
                    g_inline_shop.phase = INLINE_ENEMY_LIST;
                } else {
                    g_inline_shop.phase = INLINE_SHOP_ROOT;
                }
            }
        }
        return;
    }

    /* Phase 5: Smooth camera glide back behind player */
    if (g_inline_shop.phase == INLINE_SHOP_EXITING) {
        g_inline_shop.blend_curr -= 410; /* ~10 30Hz ticks (~0.33s) */
        if (g_inline_shop.blend_curr <= 0) {
            u32 *trig = g_inline_shop.trigger_self;
            int unload_q = g_inline_shop.quest_loaded_by_us;
            g_inline_shop.blend_prev = 0;
            g_inline_shop.blend_curr = 0;
            FUN_overlay_12__02134810();
            if (unload_q) FUN_02031ee4(FUN_02031a74());
            g_inline_shop.quest_loaded_by_us = 0;
            g_inline_shop.phase = INLINE_SHOP_CLOSED;
            g_inline_shop.catalog_ready = 0;
            g_inline_shop.cam_locked = 0;
            g_inline_shop.trigger_self = trig;
            g_inline_shop.exit_cooldown = 10;
        }
        return;
    }

    /* Active Dialog Modal (Confirm Yes/No or Info Notice) */
    if (g_inline_shop.dlg_mode != 0) {
        if (g_inline_shop.dlg_mode == 1) {
            if (FUN_020bbf6c(1u) || FUN_020bbf6c(2u)) {
                g_inline_shop.dlg_mode = 0;
                g_inline_shop.dlg_action = IDLG_ACT_NONE;
                FUN_020c193c(0u, 1u, 0, 0u, -1);
            }
            return;
        }
        /* Yes/No confirmation */
        if (FUN_020bbf6c(16u) || FUN_020bbf6c(32u) || FUN_020bbf6c(64u) || FUN_020bbf6c(128u)) {
            g_inline_shop.dlg_cursor ^= 1;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf6c(2u)) {
            g_inline_shop.dlg_mode = 0;
            g_inline_shop.dlg_action = IDLG_ACT_NONE;
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf6c(1u)) {
            int yes = (g_inline_shop.dlg_cursor == 0);
            int act = g_inline_shop.dlg_action;
            g_inline_shop.dlg_mode = 0;
            g_inline_shop.dlg_action = IDLG_ACT_NONE;
            if (!yes) {
                FUN_020c193c(0u, 1u, 0, 0u, -1);
                return;
            }
            u8 *sm = (u8 *)FUN_02086e3c();
            if (!sm || FUN_02087138(sm) == 0) return;
            u8 *pdata = (u8 *)FUN_020870c4(sm);

            if (act == IDLG_ACT_BUY) {
                int cnt = (g_inline_shop.catalog_ready == 1) ? FUN_overlay_12__021344e4() : 0;
                if (g_inline_shop.buy_sel >= 0 && g_inline_shop.buy_sel < cnt) {
                    u8 *row = (u8 *)FUN_overlay_12__021344bc(g_inline_shop.buy_sel);
                    s32 price = *(s32 *)(row + 16);
                    /* Retail shop catalog rows store quantity=0 for stackable items; set qty=1
                     * before FUN_020b028c so consumables/materials/grinders never add x0 (#76). */
                    u8 buy_item[16];
                    {
                        int bi;
                        for (bi = 0; bi < 16; bi++) buy_item[bi] = row[bi];
                    }
                    if (FUN_020849d4(buy_item) == 0) {
                        FUN_02084a1c(buy_item, 1);
                    }
                    if (g_inline_shop.mode == 5) {
                        /* Sewer Photon Collector (mode 5): Photon Drop Exchange */
                        s32 pds = FUN_overlay_12__0213220c();
                        if (pds < price) { ishop_show_info("Not enough Photon Drops."); return; }
                        if (FUN_020b028c(sm + 16, buy_item, 0) == -1) { ishop_show_info("Your pack is full."); return; }
                        {
                            u8 pd_key[16];
                            int pd_idx;
                            FUN_overlay_12__021321f4(pd_key);
                            pd_idx = FUN_020b04f4(sm + 16, pd_key);
                            if (pd_idx != -1) FUN_020b0450(sm + 16, (u32)pd_idx, price);
                            FUN_020a11b4(price);
                        }
                        FUN_020c193c(5u, 3u, 0, 0u, -1);
                        g_inline_shop.toast_ticks = 90;
                        shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                        "Trade complete! Anything else?");
                    } else {
                        s32 meseta = pdata ? *(s32 *)(pdata + 52) : 0;
                        if (meseta < price) { ishop_show_info("Not enough Meseta."); return; }
                        if (FUN_020b028c(sm + 16, buy_item, 0) == -1) { ishop_show_info("Your pack is full."); return; }
                        if (pdata) *(s32 *)(pdata + 52) = meseta - price;
                        FUN_020c193c(5u, 3u, 0, 0u, -1);
                        g_inline_shop.toast_ticks = 90;
                        shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                        "Thank you for your purchase!");
                    }
                }
            } else if (act == IDLG_ACT_SELL) {
                int t = g_inline_shop.sell_tab;
                int sel = g_inline_shop.sell_sel[t];
                if (sel >= 0 && sel < g_inline_shop.sell_counts[t]) {
                    int slot = g_inline_shop.sell_slots[t][sel];
                    s32 price = g_inline_shop.sell_prices[t][sel];
                    if (!g_inline_shop.sell_equipped[t][sel] && price > 0) {
                        u8 *it = (u8 *)FUN_020b00ac(sm + 16, slot);
                        int rem = (it && FUN_02084900(it)) ? 1 : -1;
                        if (FUN_020b0450(sm + 16, (u32)slot, rem)) {
                            if (pdata) {
                                s32 cur = *(s32 *)(pdata + 52) + price;
                                if (cur > 99999999) cur = 99999999;
                                *(s32 *)(pdata + 52) = cur;
                            }
                            FUN_020c193c(5u, 3u, 0, 0u, -1);
                            g_inline_shop.toast_ticks = 90;
                            shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                            "Sold! Need anything else?");
                            ishop_rebuild_sell_lists();
                        }
                    }
                }
            } else if (act == IDLG_ACT_CUSTOM_ELEMENT) {
                int msel = g_inline_shop.custom_mat_sel;
                if (msel >= 0 && msel < g_inline_shop.custom_mat_cnt) {
                    u8 *weap = (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_chosen_slot);
                    int mslot = g_inline_shop.custom_mat_slots[msel];
                    int eff   = g_inline_shop.custom_mat_effects[msel];
                    s32 fee   = g_inline_shop.custom_chosen_fee;
                    s32 meseta = pdata ? *(s32 *)(pdata + 52) : 0;
                    if (!weap || meseta < fee) { ishop_show_info("Not enough Meseta."); return; }
                    if (!FUN_overlay_12__02126ec4((void *)0, weap, eff)) {
                        ishop_show_info("Cannot boost this weapon with that Element.");
                        return;
                    }
                    FUN_020b0450(sm + 16, (u32)mslot, 1);
                    if (pdata) *(s32 *)(pdata + 52) = meseta - fee;
                    FUN_020c193c(0u, 23u, 0, 0u, -1);
                    g_inline_shop.toast_ticks = 120;
                    shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                    "Element Boost complete!");
                    ishop_rebuild_custom_weapons();
                    g_inline_shop.phase = INLINE_CUSTOM_WEAPON;
                }
            } else if (act == IDLG_ACT_CUSTOM_FORTIFY) {
                int asel = g_inline_shop.custom_attr_sel;
                if (asel >= 0 && asel < 4) {
                    u8 *weap = (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_chosen_slot);
                    s32 fee  = g_inline_shop.custom_chosen_fee;
                    s32 meseta = pdata ? *(s32 *)(pdata + 52) : 0;
                    if (!weap || meseta < fee) { ishop_show_info("Not enough Meseta."); return; }
                    {
                        u32 stat = (u32)(asel + 1);
                        int before = FUN_02089928(weap, stat);
                        if (before >= 65) { ishop_show_info("This attribute is already at max (65%)."); return; }
                        if (!FUN_0204dbf0(weap, stat, -1)) {
                            ishop_show_info("This weapon cannot be fortified further.");
                            return;
                        }
                        {
                            int after = FUN_02089928(weap, stat);
                            int p = 0;
                            if (pdata) *(s32 *)(pdata + 52) = meseta - fee;
                            FUN_020c193c(0u, 23u, 0, 0u, -1);
                            g_inline_shop.toast_ticks = 120;
                            p = shop_append_str(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, "Fortified ");
                            p = shop_append_str(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, kAttrNames[asel]);
                            p = shop_append_str(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, " to ");
                            p = shop_append_int(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, after);
                            p = shop_append_str(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, "% (+");
                            p = shop_append_int(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, after - before);
                            shop_append_str(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text), p, "%)!");
                            ishop_rebuild_custom_weapons();
                            g_inline_shop.phase = INLINE_CUSTOM_WEAPON;
                        }
                    }
                }
            } else if (act == IDLG_ACT_STORAGE_MOVE) {
                int t = g_inline_shop.storage_tab;
                int sel = g_inline_shop.storage_sel[t];
                if (sel >= 0 && sel < g_inline_shop.storage_counts[t]) {
                    int slot = g_inline_shop.storage_slots[t][sel];
                    int is_dep = (g_inline_shop.storage_op == 0 || g_inline_shop.storage_op == 2);
                    u8 *src = ishop_storage_src(sm, g_inline_shop.storage_op, (int *)0);
                    u8 *dst = ishop_storage_dst(sm, g_inline_shop.storage_op, (int *)0);
                    u8 *it  = (u8 *)FUN_020b00ac(src, slot);
                    if (it && FUN_0203a1fc(it) == 0 && !g_inline_shop.storage_equipped[t][sel]) {
                        u8 copy[16];
                        int is_stack = FUN_02084900(it);
                        int rem = is_stack ? 1 : -1;
                        FUN_02039534(copy, it);
                        if (is_stack) FUN_02084a1c(copy, 1);
                        if (FUN_020b028c(dst, copy, 0) == -1) {
                            ishop_show_info(is_dep ? "Destination trunk is full (or stack max)."
                                                   : "Your pack is full (or stack max).");
                            return;
                        }
                        FUN_020b0450(src, (u32)slot, rem);
                        g_inline_shop.storage_dirty = 1;
                        FUN_020c193c(0u, 0u, 0, 0u, -1);
                        g_inline_shop.toast_ticks = 90;
                        shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                        is_dep ? "Deposited into trunk!" : "Withdrawn to your pack!");
                        ishop_rebuild_storage_lists();
                    }
                }
            } else if (act == IDLG_ACT_QUEST_ACCEPT) {
                int sel = g_inline_shop.quest_sel;
                if (sel >= 0 && sel < g_inline_shop.quest_cnt) {
                    const InlineQuestEntry *q = &g_inline_shop.quests[sel];
                    g_inline_shop.party_prev_quest_rec = FUN_02031c74(FUN_02031a74());
                    FUN_02033448(DAT_02108c68, (u32)q->id, (u32)q->cat, (u32)g_inline_shop.quest_diff, 0u);
                    FUN_020c193c(6u, (q->cat == 0) ? 8u : 6u, 0, 0u, -1);
                    if (ishop_can_select_party()) {
                        g_inline_shop.party_from_root = 0;
                        g_inline_shop.party_wait_ticks = 0;
                        g_inline_shop.phase = INLINE_PARTY_WAIT_QUEST;
                        return;
                    }
                    ishop_begin_exit();
                    return;
                }
            } else if (act == IDLG_ACT_QUEST_REPORT) {
                if (ishop_has_pending_quest()) {
                    /* Run retail quest completion & reward grant (FUN_02080068 -> FUN_02078504)
                     * synchronously while quest_counter_single.rel is still loaded in FUN_02031a74()! */
                    FUN_02080068((void *)0, (void *)0);
                    FUN_020c193c(6u, 7u, 0, 0u, -1);
                    g_inline_shop.toast_ticks = 150;
                    shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                    "Quest complete! Rewards claimed.");
                    g_inline_shop.root_cursor = 0;
                }
            } else if (act == IDLG_ACT_QUEST_CANCEL) {
                if (*(s32 *)(DAT_0211a3c4 + 8) >= 0) {
                    FUN_02033400(DAT_02108c68, 7);
                    FUN_020c193c(0u, 1u, 0, 0u, -1);
                    g_inline_shop.toast_ticks = 120;
                    shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                    "Active quest canceled.");
                    if (g_inline_shop.root_cursor >= ishop_root_count(0)) {
                        g_inline_shop.root_cursor = 0;
                    }
                }
            } else if (act == IDLG_ACT_ENEMY_FORGE) {
                int sel = g_inline_shop.enemy_sel;
                if (sel >= 0 && sel < g_inline_shop.enemy_cnt) {
                    InlineEnemyEntry *ent = &g_inline_shop.enemies[sel];
                    s32 meseta = pdata ? *(s32 *)(pdata + 52) : 0;
                    u8 *part_it = (u8 *)FUN_020b00ac(sm + 16, ent->bag_slot);
                    int pqty = part_it ? FUN_020849d4(part_it) : 0;
                    int used = FUN_020b0494(sm + 16);
                    int cap  = (int)*(s16 *)(sm + 24);
                    if (meseta < ent->price) { ishop_show_info("Not enough Meseta."); return; }
                    if (pqty > 1 && used >= cap) { ishop_show_info("Your pack is full."); return; }
                    if (FUN_020b0450(sm + 16, (u32)ent->bag_slot, 1)) {
                        u8 out_item[16];
                        if (pdata) *(s32 *)(pdata + 52) = meseta - ent->price;
                        FUN_020c193c(5u, 3u, 0, 0u, -1);
                        FUN_0203955c(out_item);
                        FUN_02045990(out_item, ent->out_head);
                        FUN_overlay_12__021341d4(8u, 1u);
                        FUN_0209bf08(out_item, 0);
                        FUN_overlay_12__021341f0();
                        FUN_020b028c(sm + 16, out_item, 0);
                        g_inline_shop.toast_ticks = 120;
                        shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                        "Forged rare weapon! Check your pack.");
                        ishop_rebuild_enemy_list();
                    }
                }
            }
        }
        return;
    }

    /* Phase 2: Root Menu (Shops, Custom Shop, Storage, Guild Quest Counter) */
    if (g_inline_shop.phase == INLINE_SHOP_ROOT) {
        int rcnt = ishop_root_count(g_inline_shop.mode);
        if (g_inline_shop.root_cursor >= rcnt) g_inline_shop.root_cursor = 0;
        if (FUN_020bbf94(64u)) {
            g_inline_shop.root_cursor = (g_inline_shop.root_cursor + rcnt - 1) % rcnt;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf94(128u)) {
            g_inline_shop.root_cursor = (g_inline_shop.root_cursor + 1) % rcnt;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf6c(1u)) {
            FUN_020c193c(0u, 0u, 0, 0u, -1);
            if (g_inline_shop.mode == 4) {
                g_inline_shop.custom_op = g_inline_shop.root_cursor;
                g_inline_shop.custom_weap_sel = 0;
                ishop_rebuild_custom_weapons();
                g_inline_shop.phase = INLINE_CUSTOM_WEAPON;
            } else if (g_inline_shop.mode == 1) {
                int is_dep = (g_inline_shop.root_cursor == 0 || g_inline_shop.root_cursor == 2);
                g_inline_shop.storage_op = g_inline_shop.root_cursor;
                ishop_rebuild_storage_lists();
                g_inline_shop.storage_tab = ishop_pick_storage_tab(is_dep);
                g_inline_shop.phase = INLINE_STORAGE_LIST;
            } else if (g_inline_shop.mode == 0) {
                if (ishop_has_pending_quest()) {
                    u8 *sm = (u8 *)FUN_02086e3c();
                    u8 *pend = (u8 *)FUN_02078cb8();
                    void *mission = pend ? FUN_02031cb8(FUN_02031a74(), *(s32 *)(pend + 8), (int)(s8)pend[12]) : (void *)0;
                    s32 rew_meseta = 0;
                    int rew_cnt = 0;
                    char rbuf[128];
                    int rp = shop_append_str(rbuf, (int)sizeof(rbuf), 0, "Report quest complete?");
                    if (mission) {
                        u8 *reward = (u8 *)FUN_020942dc(mission, (int)(s8)pend[13]);
                        if (reward) {
                            u8 *list = *(u8 **)(reward + 4);
                            int cnt = (int)reward[8];
                            int ri;
                            if (cnt > 4) cnt = 4;
                            rew_meseta = *(s32 *)reward;
                            /* Retail inventory check (FUN_overlay_12__02136600 / 021366d4): block if pack full */
                            if (list && cnt > 0 && sm) {
                                for (ri = 0; ri < cnt; ri++) {
                                    u8 item[16];
                                    FUN_02094338(item, list + 12 * ri);
                                    if (FUN_020b025c(sm + 16, item) == 0) {
                                        FUN_020c193c(0u, 5u, 0, 0u, -1);
                                        ishop_show_info("Your pack is full! Make space before reporting this quest.");
                                        return;
                                    }
                                }
                            }
                            if (rew_meseta > 0 || (list && cnt > 0)) {
                                rp = shop_append_str(rbuf, (int)sizeof(rbuf), rp, " Reward: ");
                                if (rew_meseta > 0) {
                                    rp = shop_append_int(rbuf, (int)sizeof(rbuf), rp, rew_meseta);
                                    rp = shop_append_str(rbuf, (int)sizeof(rbuf), rp, " M");
                                    rew_cnt++;
                                }
                                if (list && cnt > 0) {
                                    for (ri = 0; ri < cnt; ri++) {
                                        u8 item[16];
                                        char iname[32];
                                        FUN_02094338(item, list + 12 * ri);
                                        iname[0] = '\0';
                                        if (FUN_0209ca50(iname, item, 1) && iname[0]) {
                                            if (rew_cnt > 0) rp = shop_append_str(rbuf, (int)sizeof(rbuf), rp, ", ");
                                            rp = shop_append_str(rbuf, (int)sizeof(rbuf), rp, iname);
                                            rew_cnt++;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_QUEST_REPORT;
                    shop_copy_clean(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), rbuf);
                } else {
                    int can_party = ishop_can_select_party();
                    int party_idx = can_party ? 2 : -1;
                    int cancel_idx = can_party ? 3 : 2;
                    if (g_inline_shop.root_cursor == party_idx) {
                        g_inline_shop.party_from_root = 1;
                        ishop_build_party_list();
                        g_inline_shop.phase = INLINE_PARTY_SELECT;
                    } else if (g_inline_shop.root_cursor == cancel_idx) {
                        g_inline_shop.dlg_mode = 2;
                        g_inline_shop.dlg_cursor = 0;
                        g_inline_shop.dlg_action = IDLG_ACT_QUEST_CANCEL;
                        shop_copy_clean(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text),
                                        "Cancel your active quest?");
                    } else {
                        g_inline_shop.quest_mode = g_inline_shop.root_cursor;
                        g_inline_shop.quest_sel = 0;
                        ishop_rebuild_quest_list();
                        g_inline_shop.phase = INLINE_QUEST_LIST;
                    }
                }
            } else {
                if (g_inline_shop.root_cursor == 0) {
                    g_inline_shop.phase = INLINE_SHOP_BUY;
                } else {
                    ishop_rebuild_sell_lists();
                    g_inline_shop.sell_tab = ishop_pick_sell_tab();
                    g_inline_shop.phase = INLINE_SHOP_SELL;
                }
            }
            return;
        }
        if (FUN_020bbf6c(2u)) {
            ishop_begin_exit();
            return;
        }
        return;
    }

    /* Phase 3: Buy / Sewer Photon Collector Catalog List */
    if (g_inline_shop.phase == INLINE_SHOP_BUY) {
        int cnt = (g_inline_shop.catalog_ready == 1) ? FUN_overlay_12__021344e4() : 0;
        if (g_inline_shop.mode == 2) {
            if (FUN_020bbf6c(512u) || FUN_020bbf6c(32u)) {
                g_inline_shop.buy_tab = (g_inline_shop.buy_tab + 2) % 3;
                ishop_start_catalog((u32)g_inline_shop.buy_tab);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(256u) || FUN_020bbf6c(16u)) {
                g_inline_shop.buy_tab = (g_inline_shop.buy_tab + 1) % 3;
                ishop_start_catalog((u32)g_inline_shop.buy_tab);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
        }
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                g_inline_shop.buy_sel = (g_inline_shop.buy_sel > 0) ? (g_inline_shop.buy_sel - 1) : (cnt - 1);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                g_inline_shop.buy_sel = (g_inline_shop.buy_sel + 1 < cnt) ? (g_inline_shop.buy_sel + 1) : 0;
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                u8 *row = (u8 *)FUN_overlay_12__021344bc(g_inline_shop.buy_sel);
                s32 price = *(s32 *)(row + 16);
                u8 *sm = (u8 *)FUN_02086e3c();
                u8 *pdata = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
                int is_pd = (g_inline_shop.mode == 5);
                s32 funds = is_pd ? FUN_overlay_12__0213220c() : (pdata ? *(s32 *)(pdata + 52) : 0);
                int bag_full = 0;
                if (sm && FUN_02087138(sm) != 0) {
                    int used = FUN_020b0494(sm + 16);
                    int cap = (int)*(s16 *)(sm + 24);
                    if (used >= cap && !(FUN_02084900(row) && FUN_020b04f4(sm + 16, row) != -1)) bag_full = 1;
                }
                if (funds < price) {
                    ishop_show_info(is_pd ? "Not enough Photon Drops." : "Not enough Meseta.");
                } else if (bag_full) {
                    ishop_show_info("Your pack is full.");
                } else {
                    char nbuf[32];
                    int p = 0;
                    nbuf[0] = '\0';
                    FUN_0209ca8c(nbuf, row);
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_BUY;
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        is_pd ? "Exchange for " : "Buy ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        nbuf[0] ? nbuf : "this item");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " (");
                    p = shop_append_int(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, price);
                    shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                    is_pd ? " PD)?" : " M)?");
                    FUN_020c193c(0u, 0u, 0, 0u, -1);
                }
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            if (g_inline_shop.mode == 5) {
                ishop_begin_exit();
            } else {
                g_inline_shop.phase = INLINE_SHOP_ROOT;
                FUN_020c193c(0u, 1u, 0, 0u, -1);
            }
            return;
        }
        return;
    }

    /* Phase 4: Sell Inventory (4 category tabs) */
    if (g_inline_shop.phase == INLINE_SHOP_SELL) {
        int t = g_inline_shop.sell_tab;
        int cnt = g_inline_shop.sell_counts[t];
        if (FUN_020bbf6c(512u) || FUN_020bbf6c(32u)) {
            g_inline_shop.sell_tab = (g_inline_shop.sell_tab + 3) & 3;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf6c(256u) || FUN_020bbf6c(16u)) {
            g_inline_shop.sell_tab = (g_inline_shop.sell_tab + 1) & 3;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                g_inline_shop.sell_sel[t] = (g_inline_shop.sell_sel[t] > 0) ? (g_inline_shop.sell_sel[t] - 1) : (cnt - 1);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                g_inline_shop.sell_sel[t] = (g_inline_shop.sell_sel[t] + 1 < cnt) ? (g_inline_shop.sell_sel[t] + 1) : 0;
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                int sel = g_inline_shop.sell_sel[t];
                if (g_inline_shop.sell_equipped[t][sel]) {
                    ishop_show_info("Cannot sell an equipped item.");
                } else if (g_inline_shop.sell_prices[t][sel] <= 0) {
                    ishop_show_info("This item cannot be sold.");
                } else {
                    u8 *sm = (u8 *)FUN_02086e3c();
                    u8 *it = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.sell_slots[t][sel]) : (u8 *)0;
                    char nbuf[32];
                    int p = 0;
                    nbuf[0] = '\0';
                    if (it) FUN_0209ca8c(nbuf, it);
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_SELL;
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, "Sell ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        nbuf[0] ? nbuf : "this item");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " for ");
                    p = shop_append_int(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        g_inline_shop.sell_prices[t][sel]);
                    shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " M?");
                    FUN_020c193c(0u, 0u, 0, 0u, -1);
                }
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            g_inline_shop.phase = INLINE_SHOP_ROOT;
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            return;
        }
        return;
    }

    /* Phase 7: Custom Shop (mode 4) — Step 1: Select Eligible Weapon */
    if (g_inline_shop.phase == INLINE_CUSTOM_WEAPON) {
        int cnt = g_inline_shop.custom_weap_cnt;
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                g_inline_shop.custom_weap_sel = (g_inline_shop.custom_weap_sel > 0) ? (g_inline_shop.custom_weap_sel - 1) : (cnt - 1);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                g_inline_shop.custom_weap_sel = (g_inline_shop.custom_weap_sel + 1 < cnt) ? (g_inline_shop.custom_weap_sel + 1) : 0;
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                int sel = g_inline_shop.custom_weap_sel;
                s32 fee = g_inline_shop.custom_weap_fees[sel];
                u8 *sm = (u8 *)FUN_02086e3c();
                u8 *pdata = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
                s32 meseta = pdata ? *(s32 *)(pdata + 52) : 0;
                if (meseta < fee) {
                    ishop_show_info("Not enough Meseta.");
                    return;
                }
                g_inline_shop.custom_chosen_slot = g_inline_shop.custom_weap_slots[sel];
                g_inline_shop.custom_chosen_fee  = fee;
                if (g_inline_shop.custom_op == 0) {
                    ishop_rebuild_custom_mats();
                    if (g_inline_shop.custom_mat_cnt <= 0) {
                        ishop_show_info("No Element materials in your pack.");
                        return;
                    }
                    g_inline_shop.custom_mat_sel = 0;
                } else {
                    g_inline_shop.custom_attr_sel = 0;
                }
                g_inline_shop.phase = INLINE_CUSTOM_SUB;
                FUN_020c193c(0u, 0u, 0, 0u, -1);
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            g_inline_shop.phase = INLINE_SHOP_ROOT;
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            return;
        }
        return;
    }

    /* Phase 8: Custom Shop (mode 4) — Step 2: Select Element Material OR Fortify Attribute */
    if (g_inline_shop.phase == INLINE_CUSTOM_SUB) {
        int cnt = (g_inline_shop.custom_op == 0) ? g_inline_shop.custom_mat_cnt : 4;
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                if (g_inline_shop.custom_op == 0) {
                    g_inline_shop.custom_mat_sel = (g_inline_shop.custom_mat_sel > 0) ? (g_inline_shop.custom_mat_sel - 1) : (cnt - 1);
                } else {
                    g_inline_shop.custom_attr_sel = (g_inline_shop.custom_attr_sel + 3) & 3;
                }
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                if (g_inline_shop.custom_op == 0) {
                    g_inline_shop.custom_mat_sel = (g_inline_shop.custom_mat_sel + 1 < cnt) ? (g_inline_shop.custom_mat_sel + 1) : 0;
                } else {
                    g_inline_shop.custom_attr_sel = (g_inline_shop.custom_attr_sel + 1) & 3;
                }
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                u8 *sm = (u8 *)FUN_02086e3c();
                u8 *weap = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_chosen_slot) : (u8 *)0;
                char wbuf[32];
                int p = 0;
                wbuf[0] = '\0';
                if (weap) FUN_0209ca8c(wbuf, weap);
                if (g_inline_shop.custom_op == 0) {
                    u8 *mat = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_mat_slots[g_inline_shop.custom_mat_sel]) : (u8 *)0;
                    char mbuf[32];
                    mbuf[0] = '\0';
                    if (mat) FUN_0209ca8c(mbuf, mat);
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_CUSTOM_ELEMENT;
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, "Boost ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, wbuf[0] ? wbuf : "weapon");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " with ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, mbuf[0] ? mbuf : "Element");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " (");
                    p = shop_append_int(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, g_inline_shop.custom_chosen_fee);
                    shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " M)?");
                    FUN_020c193c(0u, 0u, 0, 0u, -1);
                } else {
                    int cur_pct = weap ? FUN_02089928(weap, (u32)(g_inline_shop.custom_attr_sel + 1)) : 0;
                    if (cur_pct >= 65) {
                        ishop_show_info("This attribute is already at max (65%).");
                        return;
                    }
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_CUSTOM_FORTIFY;
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, "Fortify ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, kAttrNames[g_inline_shop.custom_attr_sel]);
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " on ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, wbuf[0] ? wbuf : "weapon");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " (");
                    p = shop_append_int(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, g_inline_shop.custom_chosen_fee);
                    shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " M)?");
                    FUN_020c193c(0u, 0u, 0, 0u, -1);
                }
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            g_inline_shop.phase = INLINE_CUSTOM_WEAPON;
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            return;
        }
        return;
    }

    /* Phase 9: Item Storage (mode 1 — 4-tab Deposit/Withdraw Personal & Joint Trunk) */
    if (g_inline_shop.phase == INLINE_STORAGE_LIST) {
        int t = g_inline_shop.storage_tab;
        int cnt = g_inline_shop.storage_counts[t];
        if (FUN_020bbf6c(512u) || FUN_020bbf6c(32u)) {
            g_inline_shop.storage_tab = (g_inline_shop.storage_tab + 3) & 3;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf6c(256u) || FUN_020bbf6c(16u)) {
            g_inline_shop.storage_tab = (g_inline_shop.storage_tab + 1) & 3;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                g_inline_shop.storage_sel[t] = (g_inline_shop.storage_sel[t] > 0) ? (g_inline_shop.storage_sel[t] - 1) : (cnt - 1);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                g_inline_shop.storage_sel[t] = (g_inline_shop.storage_sel[t] + 1 < cnt) ? (g_inline_shop.storage_sel[t] + 1) : 0;
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                int sel = g_inline_shop.storage_sel[t];
                int is_dep = (g_inline_shop.storage_op == 0 || g_inline_shop.storage_op == 2);
                int is_joint = (g_inline_shop.storage_op == 2 || g_inline_shop.storage_op == 3);
                u8 *sm = (u8 *)FUN_02086e3c();
                if (!sm || FUN_02087138(sm) == 0) return;
                if (g_inline_shop.storage_equipped[t][sel]) {
                    ishop_show_info("Cannot deposit an equipped item.");
                    return;
                }
                {
                    int dst_cap = 0;
                    u8 *src = ishop_storage_src(sm, g_inline_shop.storage_op, (int *)0);
                    u8 *dst = ishop_storage_dst(sm, g_inline_shop.storage_op, &dst_cap);
                    u8 *it  = (u8 *)FUN_020b00ac(src, g_inline_shop.storage_slots[t][sel]);
                    int dst_used = FUN_020b0494(dst);
                    if (it && dst_used >= dst_cap && !(FUN_02084900(it) && FUN_020b04f4(dst, it) != -1)) {
                        ishop_show_info(is_dep ? (is_joint ? "Joint Trunk is full." : "Personal Trunk is full.")
                                               : "Your pack is full.");
                        return;
                    }
                    {
                        char nbuf[32];
                        int p = 0;
                        nbuf[0] = '\0';
                        if (it) FUN_0209ca8c(nbuf, it);
                        g_inline_shop.dlg_mode = 2;
                        g_inline_shop.dlg_cursor = 0;
                        g_inline_shop.dlg_action = IDLG_ACT_STORAGE_MOVE;
                        p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                            is_dep ? "Deposit " : "Withdraw ");
                        p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                            nbuf[0] ? nbuf : "this item");
                        shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        is_dep ? (is_joint ? " to Joint Trunk?" : " to Personal Trunk?")
                                               : (is_joint ? " from Joint Trunk?" : " from Personal Trunk?"));
                        FUN_020c193c(0u, 0u, 0, 0u, -1);
                    }
                }
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            g_inline_shop.phase = INLINE_SHOP_ROOT;
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            return;
        }
        return;
    }

    /* Phase 10: Guild Quest Counter (mode 0 — Difficulty-tabbed Quests & Free Field) */
    if (g_inline_shop.phase == INLINE_QUEST_LIST) {
        int dcnt = g_inline_shop.quest_diff_cnt;
        int cnt  = g_inline_shop.quest_cnt;
        if (dcnt > 1) {
            if (FUN_020bbf6c(512u) || FUN_020bbf6c(32u)) {
                g_inline_shop.quest_diff = (g_inline_shop.quest_diff + dcnt - 1) % dcnt;
                g_inline_shop.quest_sel = 0;
                ishop_rebuild_quest_list();
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(256u) || FUN_020bbf6c(16u)) {
                g_inline_shop.quest_diff = (g_inline_shop.quest_diff + 1) % dcnt;
                g_inline_shop.quest_sel = 0;
                ishop_rebuild_quest_list();
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
        }
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                g_inline_shop.quest_sel = (g_inline_shop.quest_sel > 0) ? (g_inline_shop.quest_sel - 1) : (cnt - 1);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                g_inline_shop.quest_sel = (g_inline_shop.quest_sel + 1 < cnt) ? (g_inline_shop.quest_sel + 1) : 0;
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                if (*(s32 *)(DAT_0211a3c4 + 8) >= 0) {
                    ishop_show_info("You already have an active quest. Select 'Cancel Active Quest' first.");
                    return;
                }
                {
                    const InlineQuestEntry *q = &g_inline_shop.quests[g_inline_shop.quest_sel];
                    const char *tstr = (const char *)(unsigned long)FUN_02032208(FUN_02031a74(), q->id, q->cat, 0, (int)q->title_idx);
                    int p = 0;
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_QUEST_ACCEPT;
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, "Accept ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        (tstr && tstr[0]) ? tstr : "this quest");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " (");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p,
                                        kDiffNames[g_inline_shop.quest_diff % 3]);
                    shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, ")?");
                    FUN_020c193c(0u, 0u, 0, 0u, -1);
                }
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            g_inline_shop.phase = INLINE_SHOP_ROOT;
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            return;
        }
        return;
    }

    /* Phase 12: Wait 1..30 frames for newly accepted quest .rel to load so mandatory partners are known */
    if (g_inline_shop.phase == INLINE_PARTY_WAIT_QUEST) {
        void *cur_rec = FUN_02031c74(FUN_02031a74());
        int loaded_new = (cur_rec != (void *)0 && cur_rec != g_inline_shop.party_prev_quest_rec) ? 1 : 0;
        g_inline_shop.party_wait_ticks++;
        if (loaded_new || (cur_rec != (void *)0 && g_inline_shop.party_wait_ticks >= 10) ||
            g_inline_shop.party_wait_ticks >= 30) {
            int toggleable = ishop_build_party_list();
            if (toggleable > 0) {
                g_inline_shop.phase = INLINE_PARTY_SELECT;
            } else {
                ishop_commit_party_selection();
                ishop_begin_exit();
            }
        }
        return;
    }

    /* Phase 13: Single-Screen Guild Counter NPC Party Member Selection (#94) */
    if (g_inline_shop.phase == INLINE_PARTY_SELECT) {
        int rows = g_inline_shop.party_avail_cnt + 1; /* row 0 = Confirm Party, 1..N = unlocked NPCs */
        if (FUN_020bbf94(64u)) {
            g_inline_shop.party_sel = (g_inline_shop.party_sel > 0) ? (g_inline_shop.party_sel - 1) : (rows - 1);
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf94(128u)) {
            g_inline_shop.party_sel = (g_inline_shop.party_sel + 1 < rows) ? (g_inline_shop.party_sel + 1) : 0;
            FUN_020c193c(0u, 2u, 0, 0u, -1);
            return;
        }
        if (FUN_020bbf6c(8u) || (FUN_020bbf6c(1u) && g_inline_shop.party_sel == 0)) {
            /* START or Confirm row -> apply party selection immediately! */
            ishop_commit_party_selection();
            FUN_020c193c(0u, 0u, 0, 0u, -1);
            if (g_inline_shop.party_from_root) {
                g_inline_shop.toast_ticks = 120;
                shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                "Party members updated!");
                g_inline_shop.phase = INLINE_SHOP_ROOT;
            } else {
                ishop_begin_exit();
            }
            return;
        }
        if (FUN_020bbf6c(1u) && g_inline_shop.party_sel > 0) {
            int idx = g_inline_shop.party_sel - 1;
            if (idx >= 0 && idx < g_inline_shop.party_avail_cnt) {
                if (g_inline_shop.party_locked[idx]) {
                    FUN_020c193c(0u, 5u, 0, 0u, -1);
                    g_inline_shop.toast_ticks = 90;
                    shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                    "Required story partner for this quest.");
                } else if (g_inline_shop.party_selected[idx]) {
                    g_inline_shop.party_selected[idx] = 0u;
                    FUN_020c193c(0u, 1u, 0, 0u, -1);
                } else {
                    int i, cur_cnt = 0;
                    for (i = 0; i < g_inline_shop.party_avail_cnt; i++) {
                        if (g_inline_shop.party_selected[i]) cur_cnt++;
                    }
                    if (cur_cnt >= 3) {
                        FUN_020c193c(0u, 5u, 0, 0u, -1);
                        g_inline_shop.toast_ticks = 90;
                        shop_copy_clean(g_inline_shop.toast_text, (int)sizeof(g_inline_shop.toast_text),
                                        "Party full (max 3 NPC partners).");
                    } else {
                        g_inline_shop.party_selected[idx] = 1u;
                        FUN_020c193c(0u, 0u, 0, 0u, -1);
                    }
                }
            }
            return;
        }
        if (FUN_020bbf6c(2u)) {
            FUN_020c193c(0u, 1u, 0, 0u, -1);
            if (g_inline_shop.party_from_root) {
                g_inline_shop.phase = INLINE_SHOP_ROOT;
            } else {
                if (*(s32 *)(DAT_0211a3c4 + 8) >= 0) {
                    FUN_02033400(DAT_02108c68, 7);
                }
                g_inline_shop.phase = INLINE_QUEST_LIST;
            }
            return;
        }
        return;
    }

    /* Phase 11: Sewer Enemy Collector (mode 6 — 17 Enemy Parts -> Rare Weapons) */
    if (g_inline_shop.phase == INLINE_ENEMY_LIST) {
        int cnt = g_inline_shop.enemy_cnt;
        if (cnt > 0) {
            if (FUN_020bbf94(64u)) {
                g_inline_shop.enemy_sel = (g_inline_shop.enemy_sel > 0) ? (g_inline_shop.enemy_sel - 1) : (cnt - 1);
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf94(128u)) {
                g_inline_shop.enemy_sel = (g_inline_shop.enemy_sel + 1 < cnt) ? (g_inline_shop.enemy_sel + 1) : 0;
                FUN_020c193c(0u, 2u, 0, 0u, -1);
                return;
            }
            if (FUN_020bbf6c(1u)) {
                InlineEnemyEntry *ent = &g_inline_shop.enemies[g_inline_shop.enemy_sel];
                u8 *sm = (u8 *)FUN_02086e3c();
                u8 *pdata = sm ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
                s32 meseta = pdata ? *(s32 *)(pdata + 52) : 0;
                u8 *part_it = sm ? (u8 *)FUN_020b00ac(sm + 16, ent->bag_slot) : (u8 *)0;
                int pqty = part_it ? FUN_020849d4(part_it) : 0;
                int used = sm ? FUN_020b0494(sm + 16) : 0;
                int cap  = sm ? (int)*(s16 *)(sm + 24) : 40;
                if (meseta < ent->price) {
                    ishop_show_info("Not enough Meseta.");
                    return;
                }
                if (pqty > 1 && used >= cap) {
                    ishop_show_info("Your pack is full.");
                    return;
                }
                {
                    u8 prev[16];
                    char wbuf[32], pbuf[32];
                    int p = 0;
                    wbuf[0] = '\0'; pbuf[0] = '\0';
                    FUN_0203955c(prev);
                    FUN_02045990(prev, ent->out_head);
                    FUN_0209ca8c(wbuf, prev);
                    if (part_it) FUN_0209ca8c(pbuf, part_it);
                    g_inline_shop.dlg_mode = 2;
                    g_inline_shop.dlg_cursor = 0;
                    g_inline_shop.dlg_action = IDLG_ACT_ENEMY_FORGE;
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, "Forge ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, wbuf[0] ? wbuf : "weapon");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " using ");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, pbuf[0] ? pbuf : "Enemy Part");
                    p = shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " (");
                    p = shop_append_int(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, ent->price);
                    shop_append_str(g_inline_shop.dlg_text, (int)sizeof(g_inline_shop.dlg_text), p, " M)?");
                    FUN_020c193c(0u, 0u, 0, 0u, -1);
                }
                return;
            }
        }
        if (FUN_020bbf6c(2u)) {
            ishop_begin_exit();
            return;
        }
    }
}

/* Quest table records end at 0x01, followed by the next record's length.
 * Stop before that length, even when its low byte is printable. */
static void ishop_quest_text(char *dst, int cap, const char *src) {
    int i=0;
    if (src) while (i<cap-1 && src[i] && src[i]!=1) {
        dst[i]=src[i];
        i++;
    }
    dst[i]=0;
    shop_copy_clean(dst,cap,dst);
}

/* Read the full mission text before the counter unloads its catalog. Visiting
 * the office must never accept, cancel, report, or grant a reward. */
static void ishop_office_brief(PszShopUiState *out, const u8 *row, int id, int cat) {
    void *qm = FUN_02031a74();
    if (!qm || !row || (cat != 1 && cat != 2)) return;
    const char *title = (const char *)(unsigned long)FUN_02032208(qm, id, cat, 0, (s8)row[50]);
    ishop_quest_text(out->office_title, sizeof(out->office_title), title);
    const char *desc = (const char *)(unsigned long)FUN_02032208(qm, id, cat, 1, (s8)row[51]);
    ishop_quest_text(out->office_brief, sizeof(out->office_brief), desc);
}

void psz_inline_shop_query_ui(PszShopUiState *out) {
    static const char *const kAttrNames[4] = { "Native", "Beast", "Machine", "Dark" };
    static const char *const kDiffTabs[3]  = { "Normal", "Hard", "S.Hard" };
    static const char *const kDiffFull[3]  = { "Normal", "Hard", "Super Hard" };
    u8 *sm = (u8 *)FUN_02086e3c();
    void *stat_ctx = DAT_02108d04 ? (void *)((u8 *)DAT_02108d04 + 0x20) : (void *)0;
    int fm = g_inline_shop.mode;

    shop_zero_bytes(out, (u32)sizeof(*out));
    if (g_inline_shop.phase == INLINE_SHOP_CLOSED) return;

    out->active = 1;
    out->fac_mode = fm;
    if (fm == 5) out->currency_type = 1;
    else if (fm == 0 || fm == 1) out->currency_type = 2;
    else out->currency_type = 0;

    if (fm == 0) shop_copy_clean(out->title, (int)sizeof(out->title), "HUNTERS GUILD");
    else if (fm == 1) shop_copy_clean(out->title, (int)sizeof(out->title), "ITEM STORAGE");
    else if (fm == 2) shop_copy_clean(out->title, (int)sizeof(out->title), "WEAPON & ARMOR SHOP");
    else if (fm == 3) shop_copy_clean(out->title, (int)sizeof(out->title), "ITEM SHOP");
    else if (fm == 4) shop_copy_clean(out->title, (int)sizeof(out->title), "CUSTOM SHOP");
    else if (fm == 5) shop_copy_clean(out->title, (int)sizeof(out->title), "PHOTON COLLECTOR");
    else if (fm == 6) shop_copy_clean(out->title, (int)sizeof(out->title), "ENEMY COLLECTOR");
    else if (fm == 7) shop_copy_clean(out->title, (int)sizeof(out->title), "CAKE SHOP");
    else if (fm == 8) shop_copy_clean(out->title, (int)sizeof(out->title), "PIZZA SHOP");
    else shop_copy_clean(out->title, (int)sizeof(out->title), "SHOP");

    if (sm && FUN_02087138(sm) != 0) {
        u8 *pdata = (u8 *)FUN_020870c4(sm);
        if (pdata) out->meseta = *(s32 *)(pdata + 52);
        out->bag_used = FUN_020b0494(sm + 16);
        out->bag_cap  = (s32)*(s16 *)(sm + 24);
    }
    out->photon_drops = FUN_overlay_12__0213220c();

    /* During camera glide-in, glide-out, or pre-GS8 handoff, view_mode = 3 shows pure unobstructed live 3D! */
    if (g_inline_shop.phase == INLINE_SHOP_ENTERING ||
        g_inline_shop.phase == INLINE_SHOP_EXITING ||
        g_inline_shop.phase == INLINE_SHOP_PRE_GS8) {
        out->view_mode = 3;
        return;
    }

    if (g_inline_shop.dlg_mode != 0) {
        out->dialog_active = g_inline_shop.dlg_mode;
        out->dialog_cursor = g_inline_shop.dlg_cursor;
        shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text), g_inline_shop.dlg_text);
    } else if (g_inline_shop.toast_ticks > 0 && g_inline_shop.toast_text[0]) {
        shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text), g_inline_shop.toast_text);
    }

    /* ---- Root Menu ---- */
    if (g_inline_shop.phase == INLINE_SHOP_ROOT) {
        out->view_mode = 1;
        out->root_cursor = g_inline_shop.root_cursor;
        if (fm == 0) {
            if (!g_inline_shop.dlg_mode && !FUN_02084bf8(DAT_0211a51c)) {
                int pending = ishop_has_pending_quest();
                const u8 *rec = pending ? (const u8 *)FUN_02078cb8() : DAT_0211a3c4;
                int id = *(const s32 *)(rec + 8), cat = (s8)rec[12];
                out->office = 1;
                if (id >= 0 && (cat == 1 || cat == 2)) {
                    out->office = pending ? 4 : 3;
                    void *qm = FUN_02031a74();
                    if (qm) ishop_office_brief(out, FUN_02031cb8(qm, id, cat), id, cat);
                }
            }
            if (ishop_has_pending_quest()) {
                out->root_count = 1;
                shop_copy_clean(out->root_labels[0], (int)sizeof(out->root_labels[0]), "Report Quest Complete");
            } else {
                int can_party = ishop_can_select_party();
                int has_q = (*(s32 *)(DAT_0211a3c4 + 8) >= 0) ? 1 : 0;
                int rc = 0;
                shop_copy_clean(out->root_labels[rc++], (int)sizeof(out->root_labels[0]), "Accept Quest");
                shop_copy_clean(out->root_labels[rc++], (int)sizeof(out->root_labels[0]), "Free Field");
                if (can_party) shop_copy_clean(out->root_labels[rc++], (int)sizeof(out->root_labels[0]), "Select Party");
                if (has_q) shop_copy_clean(out->root_labels[rc++], (int)sizeof(out->root_labels[0]), "Cancel Active Quest");
                out->root_count = rc;
            }
        } else if (fm == 1) {
            int p_used = (sm && FUN_02087138(sm) != 0) ? FUN_020b0494(sm + 28) : 0;
            int j_used = (sm && FUN_02087138(sm) != 0) ? FUN_020b0494(sm + 40) : 0;
            int p;
            out->root_count = 4;
            p = shop_append_str(out->root_labels[0], (int)sizeof(out->root_labels[0]), 0, "Deposit Personal (");
            p = shop_append_int(out->root_labels[0], (int)sizeof(out->root_labels[0]), p, p_used);
            shop_append_str(out->root_labels[0], (int)sizeof(out->root_labels[0]), p, ")");
            p = shop_append_str(out->root_labels[1], (int)sizeof(out->root_labels[1]), 0, "Withdraw Personal (");
            p = shop_append_int(out->root_labels[1], (int)sizeof(out->root_labels[1]), p, p_used);
            shop_append_str(out->root_labels[1], (int)sizeof(out->root_labels[1]), p, ")");
            p = shop_append_str(out->root_labels[2], (int)sizeof(out->root_labels[2]), 0, "Deposit Joint (");
            p = shop_append_int(out->root_labels[2], (int)sizeof(out->root_labels[2]), p, j_used);
            shop_append_str(out->root_labels[2], (int)sizeof(out->root_labels[2]), p, ")");
            p = shop_append_str(out->root_labels[3], (int)sizeof(out->root_labels[3]), 0, "Withdraw Joint (");
            p = shop_append_int(out->root_labels[3], (int)sizeof(out->root_labels[3]), p, j_used);
            shop_append_str(out->root_labels[3], (int)sizeof(out->root_labels[3]), p, ")");
        } else if (fm == 4) {
            out->root_count = 2;
            shop_copy_clean(out->root_labels[0], (int)sizeof(out->root_labels[0]), "Element Boost");
            shop_copy_clean(out->root_labels[1], (int)sizeof(out->root_labels[1]), "Fortify Weapon");
        } else {
            out->root_count = 2;
            shop_copy_clean(out->root_labels[0], (int)sizeof(out->root_labels[0]), "Buy");
            shop_copy_clean(out->root_labels[1], (int)sizeof(out->root_labels[1]), "Sell");
        }
        if (!out->dialog_text[0]) {
            shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text), ishop_greeting(fm));
        }
        return;
    }

    /* ---- Buy / Photon Collector ---- */
    if (g_inline_shop.phase == INLINE_SHOP_BUY) {
        int cnt = (g_inline_shop.catalog_ready == 1) ? FUN_overlay_12__021344e4() : 0;
        int sel = g_inline_shop.buy_sel;
        int base = 0, n = cnt, i;
        if (cnt < 0) cnt = 0;
        if (sel < 0) sel = 0;
        if (cnt > 0 && sel >= cnt) sel = cnt - 1;

        out->view_mode = 2;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        if (fm == 2) {
            out->tab_count = 3;
            out->active_tab = g_inline_shop.buy_tab;
            shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]), "Weapons");
            shop_copy_clean(out->tab_labels[1], (int)sizeof(out->tab_labels[1]), "Armor");
            shop_copy_clean(out->tab_labels[2], (int)sizeof(out->tab_labels[2]), "Units");
        } else {
            out->tab_count = 1;
            out->active_tab = 0;
            shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]),
                            fm == 3 ? "Items" : ((fm == 7 || fm == 8) ? "Stock" : (fm == 5 ? "Exchange" : "Items")));
        }
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label),
                        fm == 5 ? "Exchange" : "Buy");
        out->item_count = cnt;
        out->sel = sel;
        if (cnt > PSZ_SHOP_MAX_ITEMS) {
            base = sel - (PSZ_SHOP_MAX_ITEMS / 2);
            if (base < 0) base = 0;
            if (base + PSZ_SHOP_MAX_ITEMS > cnt) base = cnt - PSZ_SHOP_MAX_ITEMS;
            n = PSZ_SHOP_MAX_ITEMS;
        }
        out->row_base = base;
        out->row_count = n;
        for (i = 0; i < n; i++) {
            u8 *row = (u8 *)FUN_overlay_12__021344bc(base + i);
            PszShopItemRow *r = &out->items[i];
            char nbuf[32];
            s32 price = *(s32 *)(row + 16);
            nbuf[0] = '\0';
            if (FUN_0209ca8c(nbuf, row) == 1) shop_copy_clean(r->name, (int)sizeof(r->name), nbuf);
            else shop_copy_clean(r->name, (int)sizeof(r->name), "---");
            r->price = price;
            r->qty = 0;
            r->category = row[0];
            r->rarity = (u8)shop_item_rarity(row);
            r->equipped = 0u;
            r->affordable = (fm == 5) ? ((out->photon_drops >= price) ? 1u : 0u)
                                      : ((out->meseta >= price) ? 1u : 0u);
        }
        if (cnt > 0) {
            u8 *row = (u8 *)FUN_overlay_12__021344bc(sel);
            ishop_fill_detail(out, row, *(s32 *)(row + 16), 1, out->currency_type, sm, stat_ctx);
        }
        return;
    }

    /* ---- Sell Inventory ---- */
    if (g_inline_shop.phase == INLINE_SHOP_SELL) {
        int t = g_inline_shop.sell_tab;
        int cnt = g_inline_shop.sell_counts[t];
        int sel = g_inline_shop.sell_sel[t];
        int base = 0, n = cnt, i;
        if (sel < 0) sel = 0;
        if (cnt > 0 && sel >= cnt) sel = cnt - 1;

        out->view_mode = 2;
        out->currency_type = 0;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        out->tab_count = 4;
        out->active_tab = t;
        {
            static const char *const kShortTabs[4] = { "Wpn", "Arm", "Unit", "Item" };
            for (i = 0; i < 4; i++) {
                ishop_format_tab_count(out->tab_labels[i], (int)sizeof(out->tab_labels[i]),
                                       kShortTabs[i], g_inline_shop.sell_counts[i]);
            }
        }
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Sell");
        out->item_count = cnt;
        out->sel = sel;
        if (cnt > PSZ_SHOP_MAX_ITEMS) {
            base = sel - (PSZ_SHOP_MAX_ITEMS / 2);
            if (base < 0) base = 0;
            if (base + PSZ_SHOP_MAX_ITEMS > cnt) base = cnt - PSZ_SHOP_MAX_ITEMS;
            n = PSZ_SHOP_MAX_ITEMS;
        }
        out->row_base = base;
        out->row_count = n;
        for (i = 0; i < n; i++) {
            int idx = base + i;
            u8 *it = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.sell_slots[t][idx]) : (u8 *)0;
            PszShopItemRow *r = &out->items[i];
            char nbuf[32];
            nbuf[0] = '\0';
            if (it && FUN_0209ca8c(nbuf, it) == 1) shop_copy_clean(r->name, (int)sizeof(r->name), nbuf);
            else shop_copy_clean(r->name, (int)sizeof(r->name), "---");
            r->price = g_inline_shop.sell_prices[t][idx];
            r->qty = (it && FUN_02084900(it)) ? FUN_020849d4(it) : 0;
            r->category = it ? it[0] : 3u;
            r->rarity = (u8)shop_item_rarity(it);
            r->equipped = g_inline_shop.sell_equipped[t][idx];
            r->affordable = (r->equipped == 0u && r->price > 0) ? 1u : 0u;
        }
        if (cnt > 0 && sm) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.sell_slots[t][sel]);
            if (it) {
                ishop_fill_detail(out, it, g_inline_shop.sell_prices[t][sel], 0, 0, sm, stat_ctx);
                if (g_inline_shop.sell_equipped[t][sel]) out->sel_can_act = 0;
            }
        }
        return;
    }

    /* ---- Custom Shop (mode 4) — Step 1: Eligible Weapons ---- */
    if (g_inline_shop.phase == INLINE_CUSTOM_WEAPON) {
        int cnt = g_inline_shop.custom_weap_cnt;
        int sel = g_inline_shop.custom_weap_sel;
        int n = (cnt > PSZ_SHOP_MAX_ITEMS) ? PSZ_SHOP_MAX_ITEMS : cnt;
        int i;
        out->view_mode = 2;
        out->currency_type = 0;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        out->tab_count = 1;
        out->active_tab = 0;
        shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]),
                        g_inline_shop.custom_op == 0 ? "Element Boost" : "Fortify Weapon");
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Select");
        out->item_count = cnt;
        out->sel = sel;
        out->row_base = 0;
        out->row_count = n;
        for (i = 0; i < n; i++) {
            u8 *it = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_weap_slots[i]) : (u8 *)0;
            PszShopItemRow *r = &out->items[i];
            char nbuf[32];
            nbuf[0] = '\0';
            if (it && FUN_0209ca8c(nbuf, it) == 1) shop_copy_clean(r->name, (int)sizeof(r->name), nbuf);
            else shop_copy_clean(r->name, (int)sizeof(r->name), "---");
            r->price = g_inline_shop.custom_weap_fees[i];
            r->qty = 0;
            r->category = 0u;
            r->rarity = (u8)shop_item_rarity(it);
            r->equipped = g_inline_shop.custom_weap_eq[i];
            r->affordable = (out->meseta >= r->price) ? 1u : 0u;
        }
        if (cnt > 0 && sm) {
            u8 *it = (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_weap_slots[sel]);
            s32 fee = g_inline_shop.custom_weap_fees[sel];
            if (it) {
                ishop_fill_detail(out, it, fee, 1, 0, sm, stat_ctx);
                if (g_inline_shop.custom_op == 1) {
                    /* Replace detail stats with current weapon attributes + fee for Fortify clarity */
                    int k;
                    out->stat_count = 0;
                    for (k = 0; k < 4; k++) {
                        char pbuf[16];
                        int v = FUN_02089928(it, (u32)(k + 1));
                        int p = shop_append_int(pbuf, (int)sizeof(pbuf), 0, v);
                        shop_append_str(pbuf, (int)sizeof(pbuf), p, "%");
                        shop_add_stat(out, kAttrNames[k], pbuf, v > 0 ? 1 : 0);
                    }
                    {
                        char fbuf[20];
                        int p = shop_append_int(fbuf, (int)sizeof(fbuf), 0, fee);
                        shop_append_str(fbuf, (int)sizeof(fbuf), p, " M");
                        shop_add_stat(out, "Fee", fbuf, 0);
                    }
                }
            }
        } else if (!out->dialog_text[0]) {
            shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text),
                            g_inline_shop.custom_op == 0
                            ? "No weapons eligible for Element Boost in your pack."
                            : "No max-ground weapons eligible for Fortify in your pack.");
        }
        return;
    }

    /* ---- Custom Shop (mode 4) — Step 2: Material or Attribute Picker ---- */
    if (g_inline_shop.phase == INLINE_CUSTOM_SUB) {
        u8 *weap = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_chosen_slot) : (u8 *)0;
        char wname[32];
        wname[0] = '\0';
        if (weap) FUN_0209ca8c(wname, weap);

        out->view_mode = 2;
        out->currency_type = 0;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        out->tab_count = 1;
        out->active_tab = 0;

        if (g_inline_shop.custom_op == 0) {
            int cnt = g_inline_shop.custom_mat_cnt;
            int sel = g_inline_shop.custom_mat_sel;
            int n = (cnt > PSZ_SHOP_MAX_ITEMS) ? PSZ_SHOP_MAX_ITEMS : cnt;
            int i;
            shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]), "Choose Element");
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Boost");
            out->item_count = cnt;
            out->sel = sel;
            out->row_base = 0;
            out->row_count = n;
            for (i = 0; i < n; i++) {
                u8 *mat = sm ? (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_mat_slots[i]) : (u8 *)0;
                PszShopItemRow *r = &out->items[i];
                char mbuf[32];
                mbuf[0] = '\0';
                if (mat && FUN_0209ca8c(mbuf, mat) == 1) shop_copy_clean(r->name, (int)sizeof(r->name), mbuf);
                else shop_copy_clean(r->name, (int)sizeof(r->name), "Element");
                r->price = g_inline_shop.custom_chosen_fee;
                r->qty = mat ? FUN_020849d4(mat) : 1;
                r->category = 3u;
                r->rarity = (u8)shop_item_rarity(mat);
                r->equipped = 0u;
                r->affordable = (out->meseta >= g_inline_shop.custom_chosen_fee) ? 1u : 0u;
            }
            if (cnt > 0 && sm) {
                u8 *mat = (u8 *)FUN_020b00ac(sm + 16, g_inline_shop.custom_mat_slots[sel]);
                if (mat) {
                    ishop_fill_detail(out, mat, g_inline_shop.custom_chosen_fee, 1, 0, sm, stat_ctx);
                    shop_add_stat(out, "Weapon", wname[0] ? wname : "---", 0);
                }
            }
        } else {
            int sel = g_inline_shop.custom_attr_sel;
            int k;
            shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]), "Choose Attribute");
            shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Fortify");
            out->item_count = 4;
            out->sel = sel;
            out->row_base = 0;
            out->row_count = 4;
            for (k = 0; k < 4; k++) {
                PszShopItemRow *r = &out->items[k];
                int cur = weap ? FUN_02089928(weap, (u32)(k + 1)) : 0;
                int p = 0;
                p = shop_append_str(r->name, (int)sizeof(r->name), p, kAttrNames[k]);
                p = shop_append_str(r->name, (int)sizeof(r->name), p, " (");
                p = shop_append_int(r->name, (int)sizeof(r->name), p, cur);
                shop_append_str(r->name, (int)sizeof(r->name), p, "%)");
                r->price = g_inline_shop.custom_chosen_fee;
                r->qty = 0;
                r->category = 0u;
                r->rarity = (u8)(cur >= 30 ? 4u : 1u);
                r->equipped = 0u;
                r->affordable = (cur < 65 && out->meseta >= g_inline_shop.custom_chosen_fee) ? 1u : 0u;
            }
            shop_copy_clean(out->sel_name, (int)sizeof(out->sel_name), wname[0] ? wname : "Weapon");
            shop_copy_clean(out->sel_subtitle, (int)sizeof(out->sel_subtitle), "Fortify Attribute");
            shop_copy_clean(out->sel_desc, (int)sizeof(out->sel_desc),
                            "Raises the selected enemy-type bonus by +5%, +10%, or +15% (max 65%).");
            out->sel_price = g_inline_shop.custom_chosen_fee;
            out->sel_rarity = weap ? shop_item_rarity(weap) : 1;
            {
                int cur = weap ? FUN_02089928(weap, (u32)(sel + 1)) : 0;
                out->sel_can_act = (cur < 65 && out->meseta >= g_inline_shop.custom_chosen_fee) ? 1 : 0;
            }
            for (k = 0; k < 4; k++) {
                char pbuf[16];
                int v = weap ? FUN_02089928(weap, (u32)(k + 1)) : 0;
                int p = shop_append_int(pbuf, (int)sizeof(pbuf), 0, v);
                shop_append_str(pbuf, (int)sizeof(pbuf), p, "%");
                shop_add_stat(out, kAttrNames[k], pbuf, (k == sel) ? 1 : 0);
            }
            {
                char fbuf[20];
                int p = shop_append_int(fbuf, (int)sizeof(fbuf), 0, g_inline_shop.custom_chosen_fee);
                shop_append_str(fbuf, (int)sizeof(fbuf), p, " M");
                shop_add_stat(out, "Fee", fbuf, 0);
            }
        }
        return;
    }

    /* ---- Item Storage (mode 1) ---- */
    if (g_inline_shop.phase == INLINE_STORAGE_LIST) {
        int t = g_inline_shop.storage_tab;
        int cnt = g_inline_shop.storage_counts[t];
        int sel = g_inline_shop.storage_sel[t];
        int is_dep = (g_inline_shop.storage_op == 0 || g_inline_shop.storage_op == 2);
        int is_joint = (g_inline_shop.storage_op == 2 || g_inline_shop.storage_op == 3);
        int base = 0, n = cnt, i;
        u8 *src = sm ? ishop_storage_src(sm, g_inline_shop.storage_op, (int *)0) : (u8 *)0;
        if (sel < 0) sel = 0;
        if (cnt > 0 && sel >= cnt) sel = cnt - 1;

        out->view_mode = 2;
        out->currency_type = 2;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        shop_copy_clean(out->title, (int)sizeof(out->title),
                        is_joint ? (is_dep ? "DEPOSIT -> JOINT" : "WITHDRAW <- JOINT")
                                 : (is_dep ? "DEPOSIT -> PERSONAL" : "WITHDRAW <- PERSONAL"));
        out->tab_count = 4;
        out->active_tab = t;
        {
            static const char *const kShortTabs[4] = { "Wpn", "Arm", "Unit", "Item" };
            for (i = 0; i < 4; i++) {
                ishop_format_tab_count(out->tab_labels[i], (int)sizeof(out->tab_labels[i]),
                                       kShortTabs[i], g_inline_shop.storage_counts[i]);
            }
        }
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label), is_dep ? "Deposit" : "Withdraw");
        out->item_count = cnt;
        out->sel = sel;
        if (cnt > PSZ_SHOP_MAX_ITEMS) {
            base = sel - (PSZ_SHOP_MAX_ITEMS / 2);
            if (base < 0) base = 0;
            if (base + PSZ_SHOP_MAX_ITEMS > cnt) base = cnt - PSZ_SHOP_MAX_ITEMS;
            n = PSZ_SHOP_MAX_ITEMS;
        }
        out->row_base = base;
        out->row_count = n;
        for (i = 0; i < n; i++) {
            int idx = base + i;
            u8 *it = src ? (u8 *)FUN_020b00ac(src, g_inline_shop.storage_slots[t][idx]) : (u8 *)0;
            PszShopItemRow *r = &out->items[i];
            char nbuf[32];
            nbuf[0] = '\0';
            if (it && FUN_0209ca8c(nbuf, it) == 1) shop_copy_clean(r->name, (int)sizeof(r->name), nbuf);
            else shop_copy_clean(r->name, (int)sizeof(r->name), "---");
            r->price = 0;
            r->qty = (it && FUN_02084900(it)) ? FUN_020849d4(it) : 0;
            r->category = it ? it[0] : 3u;
            r->rarity = (u8)shop_item_rarity(it);
            r->equipped = g_inline_shop.storage_equipped[t][idx];
            r->affordable = (r->equipped == 0u) ? 1u : 0u;
        }
        if (cnt > 0 && src && sm) {
            u8 *it = (u8 *)FUN_020b00ac(src, g_inline_shop.storage_slots[t][sel]);
            if (it) {
                ishop_fill_detail(out, it, 0, 0, 2, sm, stat_ctx);
                if (g_inline_shop.storage_equipped[t][sel]) out->sel_can_act = 0;
                {
                    u8 *tbox = is_joint ? (sm + 40) : (sm + 28);
                    int tused = FUN_020b0494(tbox);
                    int tcap  = (int)*(s16 *)(tbox + 8);
                    char tbuf[20];
                    int p = shop_append_int(tbuf, (int)sizeof(tbuf), 0, tused);
                    p = shop_append_str(tbuf, (int)sizeof(tbuf), p, "/");
                    shop_append_int(tbuf, (int)sizeof(tbuf), p, tcap);
                    shop_add_stat(out, is_joint ? "Joint" : "Personal", tbuf, 0);
                }
            }
        }
        return;
    }

    /* ---- Guild Quest Counter (mode 0) ---- */
    if (g_inline_shop.phase == INLINE_QUEST_LIST) {
        int dcnt = g_inline_shop.quest_diff_cnt;
        int cnt  = g_inline_shop.quest_cnt;
        int sel  = g_inline_shop.quest_sel;
        int n = (cnt > PSZ_SHOP_MAX_ITEMS) ? PSZ_SHOP_MAX_ITEMS : cnt;
        int i;
        u8 *qm = (u8 *)FUN_02031a74();
        int has_active = (*(s32 *)(DAT_0211a3c4 + 8) >= 0) ? 1 : 0;

        out->view_mode = 2;
        out->currency_type = 2;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        shop_copy_clean(out->title, (int)sizeof(out->title),
                        g_inline_shop.quest_mode == 0 ? "ACCEPT QUEST" : "FREE FIELD");
        out->tab_count = (dcnt >= 1 && dcnt <= 3) ? dcnt : 1;
        out->active_tab = g_inline_shop.quest_diff;
        for (i = 0; i < out->tab_count; i++) {
            shop_copy_clean(out->tab_labels[i], (int)sizeof(out->tab_labels[i]), kDiffTabs[i]);
        }
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Accept");
        out->item_count = cnt;
        out->sel = sel;
        out->row_base = 0;
        out->row_count = n;
        for (i = 0; i < n; i++) {
            const InlineQuestEntry *q = &g_inline_shop.quests[i];
            PszShopItemRow *r = &out->items[i];
            const char *tstr = qm ? (const char *)(unsigned long)FUN_02032208(qm, q->id, q->cat, 0, (int)q->title_idx) : (const char *)0;
            ishop_quest_text(r->name, (int)sizeof(r->name), (tstr && tstr[0]) ? tstr : "Quest");
            r->price = 0;
            r->qty = 0;
            r->category = (u8)q->cat;
            r->rarity = q->stars;
            r->equipped = q->cleared; /* Displays badge for cleared quests */
            r->affordable = has_active ? 0u : 1u;
        }
        if (cnt > 0) {
            const InlineQuestEntry *q = &g_inline_shop.quests[sel];
            const char *tstr = qm ? (const char *)(unsigned long)FUN_02032208(qm, q->id, q->cat, 0, (int)q->title_idx) : (const char *)0;
            const char *dstr = qm ? (const char *)(unsigned long)FUN_02032208(qm, q->id, q->cat, 1, (int)q->desc_idx) : (const char *)0;
            const char *ctype = (q->cat == 1) ? "Story Mission" : ((q->cat == 2) ? "Side Quest" : "Free Field");
            if (q->cat && !g_inline_shop.dlg_mode && !FUN_02084bf8(DAT_0211a51c)) {
                out->office = 2;
                ishop_office_brief(out, q->row_ptr, q->id, q->cat);
            }
            int p = 0;
            ishop_quest_text(out->sel_name, (int)sizeof(out->sel_name), (tstr && tstr[0]) ? tstr : "Quest");
            p = shop_append_str(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, ctype);
            p = shop_append_str(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, "  R");
            shop_append_int(out->sel_subtitle, (int)sizeof(out->sel_subtitle), p, (s32)q->stars);
            ishop_quest_text(out->sel_desc, (int)sizeof(out->sel_desc), (dstr && dstr[0]) ? dstr : "Head to the Teleporter after accepting.");
            out->sel_rarity = (s32)q->stars;
            out->sel_can_act = has_active ? 0 : 1;
            shop_add_stat(out, "Difficulty", kDiffFull[g_inline_shop.quest_diff % 3], 0);
            shop_add_stat(out, "Category", ctype, 0);
            shop_add_stat(out, "Status",
                          has_active ? "Quest Active" : (q->cleared ? "Cleared" : "Available"),
                          q->cleared ? 1 : (has_active ? -1 : 0));
        } else if (!out->dialog_text[0]) {
            shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text),
                            "No quests currently available in this category.");
        }
        return;
    }

    /* ---- Sewer Enemy Collector (mode 6) ---- */
    if (g_inline_shop.phase == INLINE_ENEMY_LIST) {
        int cnt = g_inline_shop.enemy_cnt;
        int sel = g_inline_shop.enemy_sel;
        int i;
        out->view_mode = 2;
        out->currency_type = 0;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        out->tab_count = 1;
        out->active_tab = 0;
        shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]), "Enemy Parts");
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label), "Forge");
        out->item_count = cnt;
        out->sel = sel;
        out->row_base = 0;
        out->row_count = cnt;
        for (i = 0; i < cnt; i++) {
            InlineEnemyEntry *ent = &g_inline_shop.enemies[i];
            PszShopItemRow *r = &out->items[i];
            u8 prev[16];
            char wbuf[32];
            wbuf[0] = '\0';
            FUN_0203955c(prev);
            FUN_02045990(prev, ent->out_head);
            if (FUN_0209ca8c(wbuf, prev) == 1) shop_copy_clean(r->name, (int)sizeof(r->name), wbuf);
            else shop_copy_clean(r->name, (int)sizeof(r->name), "Enemy Weapon");
            r->price = ent->price;
            r->qty = 0;
            r->category = prev[0];
            r->rarity = (u8)shop_item_rarity(prev);
            r->equipped = 0u;
            r->affordable = (out->meseta >= ent->price) ? 1u : 0u;
        }
        if (cnt > 0 && sm) {
            InlineEnemyEntry *ent = &g_inline_shop.enemies[sel];
            u8 prev[16];
            u8 *part_it = (u8 *)FUN_020b00ac(sm + 16, ent->bag_slot);
            FUN_0203955c(prev);
            FUN_02045990(prev, ent->out_head);
            ishop_fill_detail(out, prev, ent->price, 1, 0, sm, stat_ctx);
            if (part_it) {
                char pbuf[32];
                pbuf[0] = '\0';
                if (FUN_0209ca8c(pbuf, part_it) == 1) {
                    shop_add_stat(out, "Part Used", pbuf, 0);
                }
            }
        } else if (!out->dialog_text[0]) {
            shop_copy_clean(out->dialog_text, (int)sizeof(out->dialog_text),
                            "No Enemy Parts in your pack. Defeat monsters to collect parts!");
        }
        return;
    }

    /* ---- Single-Screen Guild Counter NPC Party Member Selection (#94) ---- */
    if (g_inline_shop.phase == INLINE_PARTY_WAIT_QUEST) {
        out->view_mode = 3;
        return;
    }
    if (g_inline_shop.phase == INLINE_PARTY_SELECT) {
        int avail = g_inline_shop.party_avail_cnt;
        int rows = avail + 1;
        int sel = g_inline_shop.party_sel;
        int i, sel_cnt = 0;
        if (sel < 0) sel = 0;
        if (sel >= rows) sel = rows - 1;

        for (i = 0; i < avail; i++) {
            if (g_inline_shop.party_selected[i]) sel_cnt++;
        }

        out->view_mode = 2;
        out->currency_type = 2;
        out->list_has_focus = (g_inline_shop.dlg_mode == 0) ? 1 : 0;
        shop_copy_clean(out->title, (int)sizeof(out->title), "SELECT PARTY");
        out->tab_count = 1;
        out->active_tab = 0;
        {
            char tbuf[16];
            int p = shop_append_str(tbuf, (int)sizeof(tbuf), 0, "Party ");
            p = shop_append_int(tbuf, (int)sizeof(tbuf), p, sel_cnt + 1);
            shop_append_str(tbuf, (int)sizeof(tbuf), p, "/4");
            shop_copy_clean(out->tab_labels[0], (int)sizeof(out->tab_labels[0]), tbuf);
        }
        shop_copy_clean(out->action_label, (int)sizeof(out->action_label),
                        (sel == 0) ? "Confirm" : "Toggle");
        out->item_count = rows;
        out->sel = sel;
        out->row_base = 0;
        out->row_count = rows;

        /* Row 0: Confirm Party & Depart */
        {
            PszShopItemRow *r = &out->items[0];
            shop_copy_clean(r->name, (int)sizeof(r->name),
                            g_inline_shop.party_from_root ? "Confirm Party" : "Confirm Party & Depart");
            r->price = 0;
            r->qty = 0;
            r->category = 3u;
            r->rarity = 3u;
            r->equipped = 0u;
            r->affordable = 1u;
        }
        /* Rows 1..avail: Unlocked NPC Partners */
        for (i = 0; i < avail; i++) {
            PszShopItemRow *r = &out->items[i + 1];
            char nbuf[24];
            char line[32];
            int p = 0;
            ishop_get_npc_name(g_inline_shop.party_avail_ids[i], nbuf, (int)sizeof(nbuf));
            if (g_inline_shop.party_locked[i]) {
                p = shop_append_str(line, (int)sizeof(line), p, "[REQ] ");
            } else if (g_inline_shop.party_selected[i]) {
                p = shop_append_str(line, (int)sizeof(line), p, "[IN]  ");
            } else {
                p = shop_append_str(line, (int)sizeof(line), p, "[  ]  ");
            }
            shop_append_str(line, (int)sizeof(line), p, nbuf);
            shop_copy_clean(r->name, (int)sizeof(r->name), line);
            r->price = 0;
            r->qty = 0;
            r->category = g_inline_shop.party_locked[i] ? 1u : 2u;
            r->rarity = g_inline_shop.party_selected[i] ? 5u : 1u;
            r->equipped = g_inline_shop.party_selected[i];
            r->affordable = g_inline_shop.party_locked[i] ? 0u : 1u;
        }

        /* Right Detail Panel: Active Party Roster & Partner Info */
        if (sel == 0) {
            shop_copy_clean(out->sel_name, (int)sizeof(out->sel_name),
                            g_inline_shop.party_from_root ? "Confirm Party" : "Confirm Party & Depart");
            shop_copy_clean(out->sel_subtitle, (int)sizeof(out->sel_subtitle), "Single-Play NPC Party");
            shop_copy_clean(out->sel_desc, (int)sizeof(out->sel_desc),
                            "Select up to 3 NPC partners below, then confirm (or press START) to head out.");
            out->sel_rarity = 3;
            out->sel_can_act = 1;
        } else {
            int idx = sel - 1;
            int nid = g_inline_shop.party_avail_ids[idx];
            char nbuf[24];
            ishop_get_npc_name(nid, nbuf, (int)sizeof(nbuf));
            shop_copy_clean(out->sel_name, (int)sizeof(out->sel_name), nbuf);
            shop_copy_clean(out->sel_subtitle, (int)sizeof(out->sel_subtitle),
                            g_inline_shop.party_locked[idx] ? "Mandatory Story Partner"
                            : (g_inline_shop.party_selected[idx] ? "In Party (Press Accept to remove)"
                                                                 : "Standby (Press Accept to add)"));
            shop_copy_clean(out->sel_desc, (int)sizeof(out->sel_desc),
                            g_inline_shop.party_locked[idx]
                            ? "This partner is required for the active story quest and cannot be removed."
                            : "Toggle this NPC partner in or out of your party (max 3 partners).");
            out->sel_rarity = g_inline_shop.party_selected[idx] ? 5 : 2;
            out->sel_can_act = g_inline_shop.party_locked[idx] ? 0 : 1;
        }
        {
            int slot_num = 1;
            char sbuf[20];
            int p = shop_append_int(sbuf, (int)sizeof(sbuf), 0, sel_cnt + 1);
            shop_append_str(sbuf, (int)sizeof(sbuf), p, " / 4");
            shop_add_stat(out, "Party Size", sbuf, (sel_cnt > 0) ? 1 : 0);
            for (i = 0; i < avail && slot_num <= 3; i++) {
                if (g_inline_shop.party_selected[i]) {
                    char lbl[12], nbuf[20];
                    int lp = shop_append_str(lbl, (int)sizeof(lbl), 0, "Slot ");
                    shop_append_int(lbl, (int)sizeof(lbl), lp, slot_num + 1);
                    ishop_get_npc_name(g_inline_shop.party_avail_ids[i], nbuf, (int)sizeof(nbuf));
                    shop_add_stat(out, lbl, nbuf, g_inline_shop.party_locked[i] ? 0 : 1);
                    slot_num++;
                }
            }
        }
    }
}

/* Single 3D render hook invoked by FUN_020343fc() (for both 30Hz and 60Hz midpoint frames):
 * Smoothly glides the camera to the fixed NPC angle and hides the player + Mag while shopping. */
void psz_inline_shop_render_3d(u8 *s, int is_midpoint) {
    u32 cam_idx;
    u8 *cam;
    s32 raw_b, t;
    s32 saved_eye[3], saved_tgt[3], saved_up[3];
    u8 *hidden[32];
    int hidden_n = 0;
    int i;

    if (!s) return;
    if (g_inline_shop.phase == INLINE_SHOP_CLOSED || !g_inline_shop.cam_locked) {
        FUN_020343b4(s);
        return;
    }

    raw_b = is_midpoint ? ((g_inline_shop.blend_prev + g_inline_shop.blend_curr) >> 1)
                        : g_inline_shop.blend_curr;
    if (raw_b <= 0) {
        FUN_020343b4(s);
        return;
    }
    if (raw_b > 4096) raw_b = 4096;

    /* Cubic smoothstep: t = b^2 * (3 - 2b) in Q12 */
    {
        s64 b2 = ((s64)raw_b * (s64)raw_b) >> 12;
        s64 f = (3 * 4096) - (2 * raw_b);
        t = (s32)((b2 * f) >> 12);
        if (t < 0) t = 0;
        if (t > 4096) t = 4096;
    }

    cam_idx = *(u32 *)(s + 100);
    cam = (cam_idx < 9u) ? ((u8 **)(s + 64))[cam_idx] : (u8 *)0;
    if (cam) {
        for (i = 0; i < 3; i++) {
            saved_eye[i] = *(s32 *)(cam + 24 + i * 4);
            saved_tgt[i] = *(s32 *)(cam + 36 + i * 4);
            saved_up[i]  = *(s32 *)(cam + 48 + i * 4);
            *(s32 *)(cam + 24 + i * 4) = saved_eye[i] + (s32)((((s64)g_inline_shop.shop_eye[i] - saved_eye[i]) * t) >> 12);
            *(s32 *)(cam + 36 + i * 4) = saved_tgt[i] + (s32)((((s64)g_inline_shop.shop_tgt[i] - saved_tgt[i]) * t) >> 12);
            *(s32 *)(cam + 48 + i * 4) = saved_up[i]  + (s32)((((s64)g_inline_shop.shop_up[i]  - saved_up[i])  * t) >> 12);
        }
        FUN_02034600(cam);
    }

    /* Turn player (bucket 2) + Mag invisible as camera moves in front of the NPC */
    if (t > 600) {
        int b;
        s32 px = g_inline_shop.player_pos[0];
        s32 py = g_inline_shop.player_pos[1];
        s32 pz = g_inline_shop.player_pos[2];
        s32 hr = g_inline_shop.hide_radius;
        for (b = 0; b < 13 && hidden_n < 32; b++) {
            u8 *p = *(u8 **)(s + 128 + b * 4);
            int guard = 0;
            while (p && hidden_n < 32 && guard++ < 256) {
                if (p != g_inline_shop.npc_obj &&
                    *(void **)p == (void *)DAT_020f8e08 &&
                    (*(u32 *)(p + 24) & 1u) != 0u) {
                    s32 ox = *(s32 *)(p + 108);
                    s32 oy = *(s32 *)(p + 112);
                    s32 oz = *(s32 *)(p + 116);
                    int is_player_bucket = (b == 2 && !(ox == 0 && oy == 0 && oz == 0));
                    int is_near_player = (!(ox == 0 && oy == 0 && oz == 0) &&
                                          ishop_dist_xz(ox, oz, px, pz) < hr &&
                                          ishop_abs32(oy - py) < 9000);
                    if (is_player_bucket || is_near_player) {
                        *(u32 *)(p + 24) &= ~1u;
                        hidden[hidden_n++] = p;
                    }
                }
                p = *(u8 **)(p + 12);
            }
        }
    }

    FUN_020343b4(s);

    for (i = 0; i < hidden_n; i++) {
        *(u32 *)(hidden[i] + 24) |= 1u;
    }
    if (cam) {
        for (i = 0; i < 3; i++) {
            *(s32 *)(cam + 24 + i * 4) = saved_eye[i];
            *(s32 *)(cam + 36 + i * 4) = saved_tgt[i];
            *(s32 *)(cam + 48 + i * 4) = saved_up[i];
        }
        FUN_02034600(cam);
    }
}

/* Override 0x02076d20: City Facility Counter/NPC interactable callback.
 * - Modes 0..8 (Guild Quest Counter, Item Storage, Weapon/Armor Shop, Item Shop,
 *   Custom Shop, Sewer Photon Collector, Sewer Enemy Collector, Rare Weapon/Armor Shops)
 *   ALL run 100% seamlessly IN-GAME inside Dairon City / Sewer (GS == 1) with live 3D
 *   camera glide, invisible player, and live 60 FPS animated 3D NPC!
 * - Mode 9 (Title Collector / Records) smoothly glides the camera first, then enters GS == 8. */
void FUN_02076d20(u32 *self) {
    if (!self || self[18] != 0u) return;
    if (g_inline_shop.exit_cooldown > 0) return;
    {
        s8 *child = (s8 *)(unsigned long)self[17];
        int mode = child ? (int)child[4] : -1;
        if (mode >= 0 && mode <= 8) {
            if (!psz_inline_shop_cam_active()) {
                /* Do NOT set self[18] = 1 for inline facilities: FUN_02076d14(self, 0)
                 * returns self[18] to the object FSM (FUN_02034a00 -> FUN_0203058c),
                 * which permanently transitions the facility to state 1 (collider disabled!)
                 * expecting a GS 8 -> GS 1 room reload. Inline shops stay in GS 1 and use
                 * psz_inline_shop_cam_active() + exit_cooldown to prevent re-entry instead! */
                psz_inline_shop_open(mode, (u32 *)0, 0);
            }
            return;
        }
        if (mode == 9) {
            if (!psz_inline_shop_cam_active()) {
                self[18] = 1u;
                psz_inline_shop_open(mode, self, 1);
            }
            return;
        }
        if (FUN_02033418(DAT_02108c68, 3, mode)) {
            self[18] = 1u;
        }
    }
}
