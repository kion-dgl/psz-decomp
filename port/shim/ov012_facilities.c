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
    static const char *const kWeap[] = {
        "Saber", "Sword", "Dagger", "Claw", "Shield",
        "Double Saber", "Spear", "Handgun", "Mech Gun", "Rifle",
        "Gunblade", "Bazooka", "Laser Cannon", "Rod", "Wand",
        "Slicer", "Special", "Mag"
    };
    return (sub < 18u) ? kWeap[sub] : "Weapon";
}

static const char *shop_item_cat_name(u8 *item) {
    if (!item) return "Item";
    if (item[0] == 0u) return shop_weapon_subtype(item[1]);
    if (item[0] == 1u) return "Armor";
    if (item[0] == 2u) return "Unit";
    if (item[0] == 3u) {
        if (item[1] == 0u) return "Consumable";
        if (item[1] == 1u) return "Tech Disk";
        if (item[1] == 2u) return "Material";
        if (item[1] == 4u) return "Enemy Part";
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
                        s32 slots = (s32)((*(u32 *)(ent + 4) >> 4) & 7u);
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

    /* Case B: Shop Root Menu (Weapon / Armor / Item Shop -> Buy / Sell) */
    if ((fm == 3u || fm == 7u || fm == 8u) && DAT_overlay_12__0213ec90) {
        s32 *sub = *(s32 **)((u8 *)DAT_overlay_12__0213ec90 + 4);
        if (sub && sub[3] == 1) {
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
    }

    /* Case C: Storage / Item Trunk Root Menu (Deposit / Withdraw / Meseta) */
    if ((fm == 1u || fm == 2u) && DAT_overlay_12__0213ec8c) {
        s32 *sub = *(s32 **)((u8 *)DAT_overlay_12__0213ec8c + 4);
        if (sub && sub[3] == 1) {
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
    }
}
