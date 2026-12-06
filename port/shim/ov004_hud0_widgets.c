/* Native port implementations for ov004 live Field HUD[0] widgets:
 *   - Party HP bars (0x0211ef64..0x0211f108)
 *   - Player HP/PP/Lv/PB gauge (0x0211f3f8..0x0211f9f4)
 *   - Action Palette hexagons (0x0211faac..0x02120138)
 *   - Minimap Radar (0x02129b94..0x0212a574, including FUN_0212a3cc alias)
 *   - Target/Chat HUD bar (0x0212afdc..0x0212b884)
 *
 * Implements only the 29 missing functions not already in src/ov004/ or
 * port/shim/ov004_gameplay.c.
 *
 * Skipped (already defined in port/shim/ov004_gameplay.c):
 *   0x0211f0e8, 0x0211fa6c, 0x0211fa90, 0x02129e94, 0x02129ee0.
 */

typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov004_mem[];
extern u8 g_arm9_mem[];

#define OV4_PTR(addr)  (g_ov004_mem + ((u32)(addr) - 0x0211e640u))
#define OV4_U32(addr)  (*(u32 *)OV4_PTR(addr))
#define OV4_S32(addr)  (*(s32 *)OV4_PTR(addr))
#define OV4_PV(addr)   (*(void **)OV4_PTR(addr))
#define ARM9_PTR(addr) (g_arm9_mem + ((u32)(addr) - 0x02000000u))
#define ARM9_PV(addr)  (*(void **)ARM9_PTR(addr))
#define ARM9_U32(addr) (*(u32 *)ARM9_PTR(addr))

/* ARM9 external callees (signatures verified against src/arm9/ and psz_game-impl.h) */
extern void  FUN_020144f0(void);
extern void  FUN_02014714(void);
extern s32   FUN_02032854(void *);
extern void  FUN_02032dfc(void *, void *);
extern const char *FUN_02033724(u32);
extern u32   FUN_020390d4(void *);
extern void *FUN_0203955c(void *);
extern s32   FUN_0203b674(void *);
extern s32   FUN_0203b694(void *);
extern s32   FUN_0206d36c(const void *, s32 *);
extern void  FUN_02071d0c(void *);
extern void *FUN_0207775c(void *);
extern void *FUN_02077794(void *);
extern void *FUN_02077930(void);
extern void  FUN_0207797c(void *, const void *);
extern void  FUN_02077b30(void *, void *);
extern void  FUN_02077b40(void *, void *);
extern s32   FUN_02077d98(void *);
extern void *FUN_02077f3c(void);
extern s32   FUN_02077fec(void *);
extern s32   FUN_02078038(void *);
extern void *FUN_02079114(void);
extern void  FUN_02079160(void *, const s32 *, u32, s32, s32, s32, s32, s32, s32);
extern s32   FUN_020849d4(void *);
extern s32   FUN_02084c1c(const void *);
extern s32   FUN_0208546c(void);
extern void *FUN_0208555c(s32);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern s32   FUN_02087138(void *);
extern void *FUN_0208bda0(void);
extern const char *FUN_0208efa8(void *, s32, s32, s32);
extern void *FUN_0208f068(void);
extern int   FUN_0209ca8c(char *, u8 *);
extern void *FUN_0209e0b0(u8 *);
extern s32   FUN_020afdf4(s32);
extern s32   FUN_020afe00(s32);
extern void *FUN_020b77e4(void);
extern void *FUN_020ba894(u32);
extern void *FUN_020c1fc8(void);
extern s32   FUN_020c2438(void *, const void *, const void *, u32);
extern s32   FUN_020c2608(void *, s32);
extern void *FUN_020c2680(void *, s32);
extern void  FUN_020c324c(void *, s32);
extern void  FUN_020c32b4(void *, u32);
extern void  FUN_020c331c(u32, u32, u32, s32);
extern void  FUN_020c3388(void *, void *);
extern s32   FUN_020c38a0(void *, const void *, s32, s32, s32);
extern void  FUN_020c38f0(void *, u32);
extern void *FUN_020c4434(void *);
extern void  FUN_020c4560(void *);

/* Missing ARM9 callees (signatures verified against arm9.bin disassembly) */
extern s32   FUN_0207386c(void *, void *);
extern s32   FUN_02077a90(void *);
extern void *FUN_02077c18(void *, s32);
extern void *FUN_02077c44(void *, s32, s32);
extern void *FUN_020ac3f0(void *);
extern void  FUN_020b76b4(void *, s32, u32);

/* Existing banked src/ov004/ callees */
extern void  FUN_overlay_4__0211f128(void *, void *, s32, s32);
extern void  FUN_overlay_4__0211f9f4(void *);
extern void  FUN_overlay_4__0211fdcc(void *);
extern s32   FUN_overlay_4__0211fe28(void *, s32);
extern void  FUN_overlay_4__0211feac(void *, s32, s32);
extern void  FUN_overlay_4__0211ff3c(void *, s32, s32);
extern s32   FUN_overlay_4__02120110(void *);
extern void  FUN_overlay_4__02129998(void *, s32, s32);
extern void  FUN_overlay_4__021299fc(void *, s32, void *);
extern void  FUN_overlay_4__02129bf0(void *);
extern void  FUN_overlay_4__02129ca8(void *);
extern void  FUN_overlay_4__0212a9bc(void *, s32);
extern void *FUN_overlay_4__0212af6c(void *);
extern void  FUN_overlay_4__0212b06c(void *);
extern s32   FUN_overlay_4__0212b20c(void *);
extern s32   FUN_overlay_4__0212b260(void *);
extern s32   FUN_overlay_4__0212b2a4(void *, void *);
extern s32   FUN_overlay_4__0212b2d0(void *, void *);
extern void  FUN_overlay_4__0212b3ec(void *, void *);
extern void  FUN_overlay_4__0212b480(void *, void *);
extern s32   FUN_overlay_4__0212b664(void *, void *);
extern s32   FUN_overlay_4__0212b780(void *);

/* Forward declarations for functions defined in this file */
void  FUN_overlay_4__0211ef64(u8 *self);
void  FUN_overlay_4__0211f084(u8 *self);
void *FUN_overlay_4__0211f3f8(u8 *self);
void *FUN_overlay_4__0211f49c(void);
void  FUN_overlay_4__0211f4a8(s32 handle);
void  FUN_overlay_4__0211f4d4(u8 *self);
void  FUN_overlay_4__0211f56c(u8 *self);
void  FUN_overlay_4__0211f66c(u8 *self);
void  FUN_overlay_4__0211f7f8(u8 *self);
void  FUN_overlay_4__0211f920(u8 *self, u32 pb);
void  FUN_overlay_4__0211f9c0(u8 *self);
void  FUN_overlay_4__0211faac(u8 *self);
void  FUN_overlay_4__0211fb08(u8 *self);
void  FUN_overlay_4__0211fc94(u8 *self, s32 *p_id);
void  FUN_overlay_4__0211fd2c(u8 *self, s32 *p_id);
s32   FUN_overlay_4__0211fdfc(u8 *self, s32 slot);
void  FUN_overlay_4__0211ff2c(u8 *self);
void  FUN_overlay_4__02120130(u8 *self, s32 handle);
void  FUN_overlay_4__02129b94(u8 *self, s32 x, s32 y);
void  FUN_overlay_4__02129bb4(u8 *self);
void  FUN_overlay_4__02129d64(u8 *self);
void  FUN_overlay_4__0212a3cc(u8 *self, s32 x, s32 z, s32 kind, u32 angle);
void  FUN_0212a3cc(u8 *self, s32 x, s32 z, s32 kind, u32 angle);
void *FUN_overlay_4__0212afdc(void);
void  FUN_overlay_4__0212b004(s32 handle);
void  FUN_overlay_4__0212b0a8(u8 *self);
void  FUN_overlay_4__0212b1f0(u8 *rec);
s32   FUN_overlay_4__0212b34c(u8 *self);
void  FUN_overlay_4__0212b854(u8 *self);
void  FUN_overlay_4__0212b864(u8 *self);

/* =========================================================================
 * Party HP Bars (0x0211ef64..0x0211f108)
 * ========================================================================= */

/* 0x0211ef64: Update/draw party member HP bars */
void FUN_overlay_4__0211ef64(u8 *self) {
    u8 records[0x88];
    s32 count;
    s32 i;

    FUN_02077794(records);
    FUN_02077b40(FUN_02077930(), records);
    count = *(s32 *)(records + 0x84);
    if (count <= 3 && count > 0) {
        for (i = 0; i < *(s32 *)(records + 0x84); i++) {
            FUN_overlay_4__0211f128(
                self + 4 + i * 0x2c,
                records + i * 0x2c,
                *(s32 *)(self + 0x8c),
                i);
        }
    }
    if (FUN_02077a90(FUN_02077930()) != 0 ||
        *(s32 *)(records + 0x84) != *(s32 *)(self + 0x98)) {
        FUN_overlay_4__0211f084(self);
    }
    *(s32 *)(self + 0x98) = *(s32 *)(records + 0x84);
    *(s32 *)(self + 0x90) += 1;
    if (*(s32 *)(self + 0x90) > 8) {
        *(s32 *)(self + 0x94) = (*(s32 *)(self + 0x94) == 0) ? 1 : 0;
        *(s32 *)(self + 0x90) = 0;
    }
    for (i = 0; i < 4; i++) {
        u8 *p = (u8 *)FUN_0208555c(i);
        if (p != (u8 *)0) {
            if (*(s32 *)(p + 0xfc) != FUN_0208546c()) {
                (void)FUN_020390d4(p);
            }
        }
    }
}

/* 0x0211f084: Redraw party member name labels */
void FUN_overlay_4__0211f084(u8 *self) {
    const s32 *y_tbl = (const s32 *)OV4_PTR(0x0212d458u);
    u8 records[0x88];
    s32 i;

    FUN_02077794(records);
    FUN_02077b40(FUN_02077930(), records);
    FUN_020c38f0(*(void **)(self + 0x88), 0u);
    for (i = 0; i < *(s32 *)(records + 0x84); i++) {
        (void)FUN_020c38a0(
            *(void **)(self + 0x88),
            records + i * 0x2c + 0x1c,
            y_tbl[i],
            0,
            2);
    }
}

/* =========================================================================
 * Player HP / PP / Lv / PB Gauge (0x0211f3f8..0x0211f9f4)
 * ========================================================================= */

/* 0x0211f3f8: Player status HUD widget constructor */
void *FUN_overlay_4__0211f3f8(u8 *self) {
    u8 st[0x24];

    *(s32 *)(self + 0x00) = -1;
    FUN_0207775c(self + 0x04);
    *(s32 *)(self + 0x28) = -1;
    *(s32 *)(self + 0x2c) = -1;
    *(s32 *)(self + 0x30) = 0;
    *(s32 *)(self + 0x34) = 0;
    *(s32 *)(self + 0x38) = 0;

    if (FUN_02087138(FUN_02086e3c()) != 0) {
        u8 *chr = (u8 *)FUN_020870c4(FUN_02086e3c());
        u32 hp;
        u32 pp;
        FUN_0207775c(st);
        st[0] = 1u;
        hp = *(u16 *)(chr + 0x38);
        *(u32 *)(st + 0x04) = hp;
        *(u32 *)(st + 0x08) = hp;
        pp = *(u16 *)(chr + 0x3a);
        *(u32 *)(st + 0x0c) = pp;
        *(u32 *)(st + 0x10) = pp;
        *(u32 *)(st + 0x14) = 0u;
        st[1] = 0u;
        FUN_0207797c(FUN_02077930(), st);
    } else {
        FUN_0207775c(st);
        st[0] = 0x64u;
        *(u32 *)(st + 0x04) = 0x270fu;
        *(u32 *)(st + 0x08) = 0x270fu;
        *(u32 *)(st + 0x0c) = 0x03e7u;
        *(u32 *)(st + 0x10) = 0x03e7u;
        *(u32 *)(st + 0x14) = 0u;
        st[1] = 0x64u;
        FUN_0207797c(FUN_02077930(), st);
    }
    FUN_02077b30(FUN_02077930(), self + 0x04);
    return self;
}

/* 0x0211f49c: Get player status HUD widget singleton */
void *FUN_overlay_4__0211f49c(void) {
    return OV4_PV(0x02192cd4u);
}

/* 0x0211f4a8: Allocate/init player status HUD widget and assign sprite handle */
void FUN_overlay_4__0211f4a8(s32 handle) {
    if (OV4_PV(0x02192cd4u) == (void *)0) {
        void *p = FUN_020ba894(0x3cu);
        if (p != (void *)0) {
            p = FUN_overlay_4__0211f3f8((u8 *)p);
        }
        OV4_PV(0x02192cd4u) = p;
    }
    *(s32 *)OV4_PV(0x02192cd4u) = handle;
}

/* 0x0211f4d4: Per-frame update/draw for player HP/PP/Lv/PB HUD widget */
void FUN_overlay_4__0211f4d4(u8 *self) {
    FUN_02077b30(FUN_02077930(), self + 4);
    FUN_020144f0();
    if ((*(u32 *)(self + 0x30) & 8u) != 0u) {
        FUN_overlay_4__0211f56c(self);
        FUN_overlay_4__0211f66c(self);
        FUN_overlay_4__0211f7f8(self);
    }
    FUN_overlay_4__0211f920(self, (u32)self[5]);
    FUN_overlay_4__021299fc(FUN_0208bda0(), 0, self + 0x20);
    FUN_overlay_4__02129998(FUN_0208bda0(), 0, *(s32 *)(self + 0x1c));
    FUN_overlay_4__0211f9c0(self);
    FUN_overlay_4__0211f9f4(self);
    FUN_02014714();
    if ((*(u32 *)(self + 0x30) & 4u) == 0u) {
        *(s32 *)(self + 0x2c) = -1;
        *(s32 *)(self + 0x28) = -1;
        *(u32 *)(self + 0x30) |= 0x0cu;
    }
}

/* 0x0211f56c: Draw player Lv, HP/MaxHP, and PP/MaxPP numeric text */
void FUN_overlay_4__0211f56c(u8 *self) {
    u8 dummy[0x10];
    s32 pos[2];
    void *num;
    u32 color;

    FUN_02071d0c(dummy);
    (void)FUN_02077fec(FUN_02077f3c());
    num = FUN_02079114();
    color = ((*(u32 *)(self + 0x30) & 2u) != 0u) ? 1u : 0u;

    /* Level */
    pos[0] = 0x37 << 12;
    pos[1] = 0xc7 << 12;
    FUN_02079160(num, pos, color, 3, (s32)self[4], -1, -1, 8, 0);

    /* Current HP */
    pos[1] = 0x35 << 14;
    FUN_02079160(num, pos, color, 4, *(s32 *)(self + 0x0c), -1, -1, 8, 0);

    /* Max HP */
    pos[0] = 0x5a << 12;
    FUN_02079160(num, pos, color, 4, *(s32 *)(self + 0x08), -1, -1, 8, 0);

    /* Current PP */
    pos[0] = 0x3e << 12;
    pos[1] = 0xe6 << 12;
    FUN_02079160(num, pos, 0u, 3, *(s32 *)(self + 0x14), -1, -1, 8, 0);

    /* Max PP */
    pos[0] = 0x61 << 12;
    FUN_02079160(num, pos, 0u, 3, *(s32 *)(self + 0x10), -1, -1, 8, 0);
}

/* 0x0211f66c: Draw player HP bar gauge with smooth step & low-HP warning */
void FUN_overlay_4__0211f66c(u8 *self) {
    s32 max_hp;
    s32 cur_hp;
    s32 ratio;
    s32 bar;
    s32 prev;
    s32 full;
    s32 rem;
    s32 low;
    void *player;

    if (*(s32 *)(self + 0x08) > 0x270f) {
        *(s32 *)(self + 0x08) = 0x270f;
    }
    if (*(s32 *)(self + 0x0c) > *(s32 *)(self + 0x08)) {
        *(s32 *)(self + 0x0c) = *(s32 *)(self + 0x08);
    }

    cur_hp = *(s32 *)(self + 0x0c);
    max_hp = *(s32 *)(self + 0x08);
    ratio = (max_hp != 0) ? ((cur_hp << 12) / max_hp) : 0;
    bar = (ratio * 0x50) >> 12;

    prev = *(s32 *)(self + 0x28);
    if (prev >= 0) {
        if (bar < prev - 2) {
            bar = prev - 2;
            if (bar < 0) {
                bar = 0;
            }
        }
        if (bar > prev + 3) {
            bar = prev + 3;
            if (bar > 0x50) {
                bar = 0x50;
            }
        }
    }

    full = bar / 8;
    rem = bar % 8;
    if (full == 0 && rem == 0 && cur_hp > 0) {
        rem = 1;
    }

    if (bar < 0x1a) {
        *(u32 *)(self + 0x30) |= 2u;
    } else {
        *(u32 *)(self + 0x30) &= ~2u;
    }
    low = ((*(u32 *)(self + 0x30) & 2u) != 0u) ? 1 : 0;

    player = ARM9_PV(0x02108d04u);
    if (player != (void *)0 && FUN_0203b674(player) == 0) {
        s32 x = 0x26 << 12;
        s32 i;
        for (i = 0; i < 10; i++) {
            s32 h = FUN_02077fec(FUN_02077f3c());
            FUN_020c331c(0x69u, (u32)x, 0xdfu << 12, h);
            x += (2 << 14);
        }
        return;
    }

    {
        const u16 *norm_tbl = (const u16 *)OV4_PTR(0x0212d514u);
        const u16 *low_tbl  = (const u16 *)OV4_PTR(0x0212d524u);
        u32 handle = (u32)FUN_02077fec(FUN_02077f3c());
        u8 draw[0x10];
        u16 full_low = low_tbl[7];
        u16 full_norm = norm_tbl[7];
        s32 i;

        FUN_02071d0c(draw);
        *(s32 *)(draw + 8) = 0x26 << 12;
        *(s32 *)(draw + 12) = 0xdf << 12;
        for (i = 0; i < full; i++) {
            *(u16 *)(draw + 0) = low ? full_low : full_norm;
            FUN_020c32b4(draw, handle);
            *(s32 *)(draw + 8) += (2 << 14);
        }
        if (rem > 0 && rem <= 8) {
            *(u16 *)(draw + 0) = low ? low_tbl[rem - 1] : norm_tbl[rem - 1];
            FUN_020c32b4(draw, handle);
        }
        *(s32 *)(self + 0x28) = bar;
    }
}

/* 0x0211f7f8: Draw player PP bar gauge with smooth step */
void FUN_overlay_4__0211f7f8(u8 *self) {
    void *player;
    s32 max_pp;
    s32 cur_pp;
    s32 ratio;
    s32 bar;
    s32 prev;
    s32 full;
    s32 rem;

    if (*(s32 *)(self + 0x10) > 0x03e7) {
        *(s32 *)(self + 0x10) = 0x03e7;
    }
    if (*(s32 *)(self + 0x14) > *(s32 *)(self + 0x10)) {
        *(s32 *)(self + 0x14) = *(s32 *)(self + 0x10);
    }

    player = ARM9_PV(0x02108d04u);
    if (player != (void *)0 && FUN_0203b694(player) == 0) {
        s32 x = 0x26 << 12;
        s32 i;
        for (i = 0; i < 10; i++) {
            s32 h = FUN_02077fec(FUN_02077f3c());
            FUN_020c331c(0x69u, (u32)x, 0xf1u << 12, h);
            x += (2 << 14);
        }
        return;
    }

    cur_pp = *(s32 *)(self + 0x14);
    max_pp = *(s32 *)(self + 0x10);
    ratio = (max_pp != 0) ? ((cur_pp << 12) / max_pp) : 0;
    bar = (ratio * 0x50) >> 12;

    prev = *(s32 *)(self + 0x2c);
    if (prev >= 0) {
        if (bar < prev - 3) {
            bar = prev - 3;
            if (bar < 0) {
                bar = 0;
            }
        }
        if (bar > prev + 3) {
            bar = prev + 3;
            if (bar > 0x50) {
                bar = 0x50;
            }
        }
    }

    full = bar / 8;
    rem = bar % 8;
    if (full == 0 && rem == 0 && cur_pp > 0) {
        rem = 1;
    }

    {
        const u16 *pp_tbl = (const u16 *)OV4_PTR(0x0212d534u);
        u8 draw[0x10];
        u16 full_tile = pp_tbl[7];
        s32 i;

        FUN_02071d0c(draw);
        *(s32 *)(draw + 8) = 0x26 << 12;
        *(s32 *)(draw + 12) = 0xf1 << 12;
        for (i = 0; i < full; i++) {
            *(u16 *)(draw + 0) = full_tile;
            FUN_020c32b4(draw, *(u32 *)(self + 0));
            *(s32 *)(draw + 8) += (2 << 14);
        }
        if (rem > 0 && rem <= 8) {
            *(u16 *)(draw + 0) = pp_tbl[rem - 1];
            FUN_020c32b4(draw, *(u32 *)(self + 0));
        }
        *(s32 *)(self + 0x2c) = bar;
    }
}

/* 0x0211f920: Draw player Photon Blast gauge */
void FUN_overlay_4__0211f920(u8 *self, u32 pb) {
    const u16 *pb_tbl;
    u8 draw[0x10];
    s32 seg;

    if (*(s32 *)(self + 0) == -1) {
        return;
    }
    if (pb > 0x64u) {
        pb = 0x64u;
    }
    if (pb == 0u) {
        return;
    }
    seg = ((s32)pb / 25) - 1;
    if (seg < 0) {
        return;
    }
    pb_tbl = (const u16 *)OV4_PTR(0x0212d50cu);
    if (seg >= 4) {
        seg = 3;
    }

    FUN_02071d0c(draw);
    *(s32 *)(draw + 8) = 0x07 << 12;
    *(s32 *)(draw + 12) = 0xd2 << 12;

    *(s32 *)(self + 0x34) += 1;
    if (*(s32 *)(self + 0x34) > 8) {
        *(s32 *)(self + 0x34) = 0;
        *(s32 *)(self + 0x38) = (*(s32 *)(self + 0x38) == 0) ? 1 : 0;
    }

    if (pb == 0x64u && *(s32 *)(self + 0x38) != 0) {
        *(u16 *)(draw + 0) = 0x13u;
        FUN_020c32b4(draw, *(u32 *)(self + 0));
    } else {
        *(u16 *)(draw + 0) = pb_tbl[seg];
        FUN_020c32b4(draw, *(u32 *)(self + 0));
    }
}

/* 0x0211f9c0: Draw player class/status icon */
void FUN_overlay_4__0211f9c0(u8 *self) {
    u8 draw[0x10];
    u32 handle;

    FUN_02071d0c(draw);
    *(u16 *)(draw + 0) = (u16)*(u32 *)(self + 0x18);
    *(s32 *)(draw + 8) = 0x0d << 12;
    *(s32 *)(draw + 12) = 0x36 << 14;
    handle = (u32)FUN_02077fec(FUN_02077f3c());
    FUN_020c32b4(draw, handle);
}

/* =========================================================================
 * Action Palette Hexagons (0x0211faac..0x02120138)
 * ========================================================================= */

/* 0x0211faac: Async load Action Palette icon sprite sheets */
void FUN_overlay_4__0211faac(u8 *self) {
    s32 h2;

    if (*(s32 *)(self + 0x24) != 0) {
        return;
    }
    if (*(s32 *)(self + 0x08) == -1) {
        *(s32 *)(self + 0x08) = FUN_020c2438(
            FUN_020c1fc8(),
            OV4_PTR(0x0212e6d8u),
            OV4_PTR(0x0212e6f4u),
            2u);
        return;
    }
    h2 = *(s32 *)(self + 0x0c);
    if (h2 == -1) {
        *(s32 *)(self + 0x0c) = FUN_020c2438(
            FUN_020c1fc8(),
            OV4_PTR(0x0212e708u),
            OV4_PTR(0x0212e724u),
            2u);
        return;
    }
    *(s32 *)(self + 0x24) = FUN_020c2608(FUN_020c1fc8(), h2);
}

/* 0x0211fb08: Main Action Palette update & hexagon icon draw */
void FUN_overlay_4__0211fb08(u8 *self) {
    const s32 *coords = (const s32 *)OV4_PTR(0x0212d58cu);
    s32 set;

    FUN_overlay_4__0211fdcc(self);
    FUN_020144f0();

    for (set = 0; set < 2; set++) {
        if (set == *(s32 *)(self + 0)) {
            s32 slot;
            for (slot = 0; slot < 3; slot++) {
                u8 *ent = (u8 *)FUN_02077c18(FUN_02077930(), slot);
                s32 icon_id = *(s32 *)(ent + 4);
                if (icon_id == -1 || icon_id == 0x2a) {
                    continue;
                }
                if (*(s32 *)(ent + 0) != 4) {
                    FUN_overlay_4__0211fd2c(self, (s32 *)(ent + 4));
                }
                if (FUN_overlay_4__02120110(self) == 1) {
                    s32 cur_id = *(s32 *)(ent + 4);
                    u32 sprite_idx;
                    s32 sheet_idx;
                    s32 handle;
                    if (cur_id >= 0x1b && cur_id <= 0x29) {
                        FUN_overlay_4__0211ff3c(self, slot, cur_id);
                    }
                    cur_id = *(s32 *)(ent + 4);
                    sprite_idx = (u32)FUN_020afe00(cur_id);
                    sheet_idx = FUN_020afdf4(cur_id);
                    handle = *(s32 *)(self + 8 + sheet_idx * 4);
                    FUN_020c331c(
                        sprite_idx,
                        (u32)coords[slot * 2],
                        (u32)coords[slot * 2 + 1],
                        handle);
                }
                (void)FUN_overlay_4__0211fe28(self, *(s32 *)(self + 0x20));
                switch (*(u32 *)(ent + 0)) {
                case 2u:
                    (void)FUN_overlay_4__0211fdfc(self, slot);
                    *(s32 *)(ent + 0) = 1;
                    break;
                case 3u:
                    FUN_overlay_4__0211feac(self, slot, 3);
                    break;
                case 4u:
                    FUN_overlay_4__0211feac(self, slot, 1);
                    FUN_overlay_4__0211fc94(self, (s32 *)(ent + 4));
                    break;
                case 5u:
                    FUN_overlay_4__0211ff2c(self);
                    *(s32 *)(ent + 0) = 1;
                    break;
                default:
                    break;
                }
            }
        } else {
            s32 slot;
            for (slot = 0; slot < 3; slot++) {
                u8 *ent = (u8 *)FUN_02077c44(FUN_02077930(), set, slot);
                FUN_overlay_4__0211fd2c(self, (s32 *)(ent + 4));
                *(s32 *)(ent + 0) = 1;
            }
        }
    }

    if (FUN_overlay_4__02120110(self) == 1 && *(s32 *)(self + 0) == 1) {
        FUN_020c331c(2u, 0xddu << 12, 0xc2u << 12, *(s32 *)(self + 4));
    }
    FUN_02014714();
}

/* 0x0211ffbc: Map Action Palette slot icon ID (27..41) -> packed 4-byte ItemKey.
 * Overrides src/ov004/FUN_overlay_4__0211ffbc.c which returns a 4-byte struct by value:
 * ARM EABI returns 4-byte structs in r0 (matching caller FUN_overlay_4__02120084's u32),
 * whereas wasm32 ABI converts struct returns to hidden sret+void, causing signature_mismatch
 * to return 0 so Action Palette item counts always displayed 0 (issue #54). */
u32 FUN_overlay_4__0211ffbc(void *unused, s32 id) {
    u8 key[4];
    (void)unused;
    key[0] = 3;
    key[1] = 0;
    key[2] = 0xff;
    key[3] = 0;
    switch (id) {
    case 27: key[2] = 0;  break;
    case 28: key[2] = 1;  break;
    case 29: key[2] = 2;  break;
    case 30: key[2] = 8;  break;
    case 31: key[2] = 3;  break;
    case 32: key[2] = 4;  break;
    case 33: key[2] = 5;  break;
    case 34: key[2] = 6;  break;
    case 35: key[2] = 7;  break;
    case 36: key[2] = 11; break;
    case 37: key[2] = 9;  break;
    case 38: key[1] = 2; key[2] = 0; break;
    case 39: key[1] = 2; key[2] = 1; break;
    case 40: key[1] = 2; key[2] = 2; break;
    case 41: key[1] = 2; key[2] = 3; break;
    default:
        return 0xffffffffu;
    }
    return (u32)key[0] | ((u32)key[1] << 8) | ((u32)key[2] << 16) | ((u32)key[3] << 24);
}

/* 0x0211fc94: Switch Action Palette icon ID to charged variant */
void FUN_overlay_4__0211fc94(u8 *self, s32 *p_id) {
    switch (*p_id) {
    case 1:
        *p_id = 3;
        break;
    case 2:
        *(s32 *)(self + 0x28) = 2;
        *p_id = 3;
        break;
    case 5:
        *p_id = 6;
        break;
    case 7:
        *p_id = 8;
        break;
    case 9:
        *p_id = 10;
        break;
    case 11:
        *p_id = 12;
        break;
    case 13:
        *p_id = 14;
        break;
    case 15:
        *p_id = 16;
        break;
    case 17:
        *p_id = 18;
        break;
    case 19:
        *p_id = 20;
        break;
    case 21:
        *p_id = 22;
        break;
    case 23:
        *p_id = 24;
        break;
    case 25:
        *p_id = 26;
        break;
    default:
        break;
    }
}

/* 0x0211fd2c: Revert Action Palette icon ID from charged variant */
void FUN_overlay_4__0211fd2c(u8 *self, s32 *p_id) {
    switch (*p_id) {
    case 3:
        if (*(s32 *)(self + 0x28) == 2) {
            *p_id = 2;
            *(s32 *)(self + 0x28) = -1;
        } else {
            *p_id = 1;
        }
        break;
    case 6:
        *p_id = 5;
        break;
    case 8:
        *p_id = 7;
        break;
    case 10:
        *p_id = 9;
        break;
    case 12:
        *p_id = 11;
        break;
    case 14:
        *p_id = 13;
        break;
    case 16:
        *p_id = 15;
        break;
    case 18:
        *p_id = 17;
        break;
    case 20:
        *p_id = 19;
        break;
    case 22:
        *p_id = 21;
        break;
    case 24:
        *p_id = 23;
        break;
    case 26:
        *p_id = 25;
        break;
    default:
        break;
    }
}

/* 0x0211fdfc: Start Action Palette slot highlight animation */
s32 FUN_overlay_4__0211fdfc(u8 *self, s32 slot) {
    *(s32 *)(self + 0x20) = slot;
    *(s32 *)(self + 0x1c) = 1;
    *(s32 *)(self + 0x14) = 0;
    *(s32 *)(self + 0x18) = 0;
    return 1;
}

/* 0x0211ff2c: Stop Action Palette slot highlight animation */
void FUN_overlay_4__0211ff2c(u8 *self) {
    *(s32 *)(self + 0x1c) = -1;
    *(s32 *)(self + 0x14) = 0;
    *(s32 *)(self + 0x18) = 0;
}

/* 0x02120130: Assign base sprite handle and reset ready flag */
void FUN_overlay_4__02120130(u8 *self, s32 handle) {
    *(s32 *)(self + 4) = handle;
    *(s32 *)(self + 0x24) = 0;
}

/* =========================================================================
 * Minimap Radar (0x02129b94..0x0212a574)
 * ========================================================================= */

/* 0x02129b94: Set radar center position and mark active */
void FUN_overlay_4__02129b94(u8 *self, s32 x, s32 y) {
    *(s32 *)(self + 0x310) = x;
    *(s32 *)(self + 0x314) = y + 0xc0;
    FUN_overlay_4__0212a9bc(self, 3);
    OV4_U32(0x02197f2cu) = 1u;
}

/* 0x02129bb4: Per-frame Minimap Radar update and draw */
void FUN_overlay_4__02129bb4(u8 *self) {
    s32 i;

    if (OV4_U32(0x02197f2cu) != 0u) {
        FUN_overlay_4__02129ca8(self);
    }
    FUN_overlay_4__02129d64(self);
    for (i = 0; i < 4; i++) {
        self[0x318 + i] = 0u;
        FUN_overlay_4__02129bf0(self + 0x18 + i * 0x14);
    }
}

/* 0x02129d64: Render all active Minimap Radar sprites */
void FUN_overlay_4__02129d64(u8 *self) {
    s32 h = FUN_02077fec(FUN_02077f3c());
    s32 local_slot = *(s32 *)(self + 0);
    s32 i;

    if (*(s32 *)(self + local_slot * 0x14 + 0x28) == 1) {
        void *res = FUN_020c2680(FUN_020c1fc8(), h);
        FUN_020c3388(self + 0x18 + *(s32 *)(self + 0) * 0x14, res);
    }

    for (i = 0; i < 4; i++) {
        if (*(s32 *)(self + i * 0x14 + 0x28) == 1 && i != *(s32 *)(self + 0)) {
            void *res = FUN_020c2680(FUN_020c1fc8(), h);
            FUN_020c3388(self + 0x18 + i * 0x14, res);
        }
    }

    FUN_020144f0();
    for (i = 0; i < 8; i++) {
        u8 *ent = self + 0x68 + i * 0x14;
        if (*(s32 *)(ent + 0x10) == 1) {
            u16 id = *(u16 *)(ent + 0);
            if ((u16)(id + 0xffb6u) <= 1u) {
                FUN_020c32b4(ent, (u32)h);
            } else {
                u32 h2 = (u32)FUN_02078038(FUN_02077f3c());
                FUN_020c32b4(ent, h2);
            }
        }
    }
    FUN_02014714();

    for (i = 0; i < 25; i++) {
        u8 *ent = self + 0x108 + i * 0x14;
        if (*(s32 *)(ent + 0x10) == 1) {
            void *res = FUN_020c2680(FUN_020c1fc8(), h);
            FUN_020c3388(ent, res);
        }
    }

    if (*(s32 *)(self + 0x30c) == 1) {
        FUN_020c324c(self + 0x2fc, h);
    }

    if (*(s32 *)(self + 0x14) == 1) {
        if (FUN_020c2608(FUN_020c1fc8(), *(s32 *)(self + 0x320)) != 0) {
            void *res = FUN_020c2680(FUN_020c1fc8(), *(s32 *)(self + 0x320));
            FUN_020c3388(self + 4, res);
        }
    }
}

/* 0x0212a3cc: Plot an object/door/warp marker onto the Minimap Radar */
void FUN_overlay_4__0212a3cc(u8 *self, s32 x, s32 z, s32 kind, u32 angle) {
    const u16 *tbl = (const u16 *)OV4_PTR(0x0212e3ccu);
    s32 event[5];
    s32 room_rot;
    u8 *ent;
    s32 cx;
    s32 cy;
    s32 rx = 0;
    s32 rz = 0;
    u16 rot = 0u;
    s32 ox = 0;
    s32 oy = 0;

    FUN_02032dfc(event, ARM9_PV(0x02108c64u));
    if (FUN_0206d36c(event, (s32 *)0) != 0) {
        return;
    }

    room_rot = FUN_02032854(ARM9_PV(0x02108c64u));
    ent = self + 0x108 + kind * 0x14;
    if (*(s32 *)(ent + 0x10) == 0) {
        *(s32 *)(ent + 0x10) = 1;
        *(u16 *)(ent + 0) = tbl[kind * 2];
        FUN_020b76b4(
            FUN_020b77e4(),
            kind,
            (u32)(u16)((angle + (u32)room_rot) & 0xffffu));
    }

    cx = *(s32 *)(self + 0x310) << 12;
    cy = *(s32 *)(self + 0x314) << 12;

    if (room_rot == 0) {
        rx = x;
        rz = z;
    } else if (room_rot == 0x4000) {
        rx = z;
        rz = -x;
    } else if (room_rot == 0x8000) {
        rx = -x;
        rz = -z;
    } else if (room_rot == 0xc000) {
        rx = -z;
        rz = x;
    }

    if (tbl[kind * 2 + 1] == 1u) {
        u16 tmp = (u16)((0x10000u - angle) & 0xffffu);
        rot = (u16)((tmp + (u32)room_rot) & 0xffffu);
        if (room_rot == 0x4000 || room_rot == 0xc000) {
            rot = (u16)((rot + 0x8000u) & 0xffffu);
        }
    }

    if (rot == 0x4000u) {
        ox = -0x1000;
    } else if (rot == 0x8000u) {
        ox = -0x1000;
        oy = -0x1000;
    } else if (rot == 0xc000u) {
        oy = -0x1000;
    }

    *(s32 *)(ent + 8)  = ox + cx + (s32)(((s64)rx * 0x1249LL + 0x800LL) >> 12);
    *(s32 *)(ent + 12) = oy + cy + (s32)(((s64)rz * 0x1249LL + 0x800LL) >> 12);
    *(u16 *)(ent + 2)  = rot;
}

/* Unprefixed alias required by ARM9 callers (FUN_02077114, FUN_02079b20,
 * FUN_0208c13c, FUN_020b800c) */
void FUN_0212a3cc(u8 *self, s32 x, s32 z, s32 kind, u32 angle) {
    FUN_overlay_4__0212a3cc(self, x, z, kind, angle);
}

/* =========================================================================
 * Target / Chat HUD Bar (0x0212afdc..0x0212b884)
 * ========================================================================= */

/* 0x0212afdc: Get or allocate Target/Chat HUD singleton */
void *FUN_overlay_4__0212afdc(void) {
    if (OV4_PV(0x02197f3cu) == (void *)0) {
        void *p = FUN_020ba894(0x84u);
        if (p != (void *)0) {
            p = FUN_overlay_4__0212af6c(p);
        }
        OV4_PV(0x02197f3cu) = p;
    }
    return OV4_PV(0x02197f3cu);
}

/* Native Single-Screen Target Info shadow state (immune to Start Menu VRAM resets) */
static s32  g_tgt_mode = 0;
static s32  g_tgt_attr = -1;
static s32  g_tgt_extra = 0;
static char g_tgt_name[32];
static char g_tgt_desc[64];

static void tgt_copy_clean(char *dst, int cap, const char *src) {
    int out = 0;
    int prev_sp = 0;
    if (!dst || cap <= 0) return;
    dst[0] = '\0';
    if (!src) return;
    while (*src && out + 1 < cap) {
        u8 c = (u8)*src++;
        if (c == '\r' || c == '\n' || c == '\t') {
            if (out > 0 && !prev_sp) { dst[out++] = ' '; prev_sp = 1; }
        } else if (c >= 0x20u && c <= 0x7eu) {
            if (c == ' ') {
                if (out > 0 && !prev_sp) { dst[out++] = ' '; prev_sp = 1; }
            } else {
                dst[out++] = (char)c;
                prev_sp = 0;
            }
        }
    }
    while (out > 0 && dst[out - 1] == ' ') out--;
    dst[out] = '\0';
}

static void tgt_fmt_meseta(char *dst, int cap, s32 amt) {
    char rev[16];
    int rn = 0, out = 0;
    u32 v = (amt > 0) ? (u32)amt : 0u;
    const char *suf = " Meseta";
    if (v == 0u) {
        rev[rn++] = '0';
    } else {
        while (v > 0u && rn < 15) {
            rev[rn++] = (char)('0' + (v % 10u));
            v /= 10u;
        }
    }
    while (rn > 0 && out + 1 < cap) dst[out++] = rev[--rn];
    while (*suf && out + 1 < cap) dst[out++] = *suf++;
    dst[out] = '\0';
}

static void tgt_clear_shadow(void) {
    g_tgt_mode = 0;
    g_tgt_attr = -1;
    g_tgt_extra = 0;
    g_tgt_name[0] = '\0';
    g_tgt_desc[0] = '\0';
}

/* Read-only query for Single-Screen HUD[0]: 1 iff target info card is active */
s32 psz_ov4_target_info_active(void) {
    return (g_tgt_mode > 0) ? 1 : 0;
}

void psz_ov4_query_target_info(s32 *out_mode, s32 *out_attr, s32 *out_extra,
                               char *out_name, int name_cap,
                               char *out_desc, int desc_cap) {
    if (out_mode)  *out_mode  = g_tgt_mode;
    if (out_attr)  *out_attr  = g_tgt_attr;
    if (out_extra) *out_extra = g_tgt_extra;
    tgt_copy_clean(out_name, name_cap, g_tgt_name);
    tgt_copy_clean(out_desc, desc_cap, g_tgt_desc);
}

/* 0x0212b004: Allocate/init Target/Chat HUD singleton and assign sprite handle */
void FUN_overlay_4__0212b004(s32 handle) {
    u8 *tgt;
    if (OV4_PV(0x02197f3cu) == (void *)0) {
        void *p = FUN_020ba894(0x84u);
        if (p != (void *)0) {
            p = FUN_overlay_4__0212af6c(p);
        }
        OV4_PV(0x02197f3cu) = p;
    }
    tgt = (u8 *)OV4_PV(0x02197f3cu);
    if (tgt != (u8 *)0) {
        *(s32 *)(tgt + 8) = handle;
        /* Invalidate cached text flag whenever HUD[0] re-enters (e.g. after Start Menu) */
        FUN_overlay_4__0212b06c(tgt);
        *(s32 *)(tgt + 0x0c) = 0;
        *(s32 *)(tgt + 0x10) = 0;
        *(s32 *)(tgt + 0x44) = 0;
        FUN_overlay_4__0212b1f0(tgt + 0x5c);
    }
    tgt_clear_shadow();
}

/* 0x0212b0a8: Per-frame update/draw for Target/Chat HUD bar */
void FUN_overlay_4__0212b0a8(u8 *self) {
    s32 shown = 0;
    s32 prev_mode = *(s32 *)(self + 0x0c);
    void *player;
    void *target = (void *)0;

    if (FUN_02084c1c(ARM9_PTR(0x0211a51cu)) != 0) {
        (void)FUN_overlay_4__0212b34c(self);
    }

    player = ARM9_PV(0x02108d04u);
    if (player != (void *)0) {
        target = FUN_020ac3f0(player);
        if (FUN_overlay_4__0212b2d0(self, target) == 1) {
            shown = 1;
            *(s32 *)(self + 0x10) = 1;
            *(s32 *)(self + 0x0c) = 1;
        } else if (FUN_overlay_4__0212b20c(self) == 1) {
            *(s32 *)(self + 0x10) = 3;
            *(s32 *)(self + 0x0c) = 3;
            shown = 1;
        } else if (FUN_overlay_4__0212b2a4(self, target) == 1) {
            *(s32 *)(self + 0x10) = 2;
            *(s32 *)(self + 0x0c) = 2;
            shown = 1;
        } else if (FUN_overlay_4__0212b260(self) == 1) {
            *(s32 *)(self + 0x10) = 4;
            *(s32 *)(self + 0x0c) = 4;
            shown = 1;
        }
    }

    if (FUN_02084c1c(ARM9_PTR(0x0211a51cu)) != 0) {
        if (shown == 0) {
            shown = FUN_overlay_4__0212b780(self);
            if (shown == 1) {
                *(s32 *)(self + 0x0c) = 5;
            }
        }
        if (*(s32 *)(self + 0x0c) != 5) {
            FUN_overlay_4__0212b854(self);
        }
    }

    if (shown == 0) {
        s32 sticky = *(s32 *)(self + 0x10);
        if (sticky == 1) {
            s32 t = *(s32 *)(self + 0x44) + 1;
            *(s32 *)(self + 0x44) = t;
            if (t > 0x1e) {
                *(s32 *)(self + 0x10) = 0;
                FUN_overlay_4__0212b1f0(self + 0x5c);
                *(s32 *)(self + 0x44) = 0;
            } else {
                FUN_overlay_4__0212b3ec(self, self + 0x5c);
                *(s32 *)(self + 0x0c) = 1;
                shown = 1;
            }
        } else if (sticky == 3) {
            s32 t = *(s32 *)(self + 0x44) + 1;
            *(s32 *)(self + 0x44) = t;
            if (t > 0x1e) {
                *(s32 *)(self + 0x10) = 0;
                (void)FUN_0203955c(self + 0x4c);
                *(s32 *)(self + 0x44) = 0;
            } else {
                FUN_overlay_4__0212b480(self, self + 0x4c);
                *(s32 *)(self + 0x0c) = 3;
                shown = 1;
            }
        }
    }

    if (shown == 0) {
        FUN_overlay_4__0212b06c(self);
        *(s32 *)(self + 0x10) = 0;
        (void)FUN_0203955c(self + 0x4c);
        FUN_overlay_4__0212b1f0(self + 0x5c);
        *(s32 *)(self + 0x44) = 0;
        *(s32 *)(self + 0x0c) = 0;
        tgt_clear_shadow();
        return;
    }

    if (*(s32 *)(self + 0x0c) != prev_mode) {
        *(s32 *)(self + 0x44) = 0;
        if (prev_mode != 0) {
            /* Clear stale DS text only when switching between two active modes;
             * allow next frame's renderer to repaint cleanly. */
            FUN_overlay_4__0212b06c(self);
        }
    }

    /* Populate authoritative native Target Info shadow state for Single-Screen hosts */
    {
        s32 mode = *(s32 *)(self + 0x0c);
        if (mode == 1) {
            /* Enemy */
            s32 attr = *(s32 *)(self + 116);
            s32 scnt = *(s32 *)(self + 120);
            s32 s0 = *(s32 *)(self + 124);
            s32 s1 = *(s32 *)(self + 128);
            g_tgt_mode = 1;
            g_tgt_attr = attr;
            g_tgt_extra = (scnt & 0xff) | ((s0 & 0xff) << 8) | ((s1 & 0xff) << 16);
            tgt_copy_clean(g_tgt_name, (int)sizeof(g_tgt_name), (const char *)(self + 0x5c));
            g_tgt_desc[0] = '\0';
        } else if (mode == 3) {
            /* Dropped Field Item / Meseta */
            u8 *entry = self + 0x4c;
            u32 key_w = ((u32)entry[0] << 24) | ((u32)entry[1] << 16) | ((u32)entry[2] << 8) | entry[3];
            if (key_w != 0xffffffffu) {
                g_tgt_mode = 3;
                g_tgt_attr = (s32)entry[0];
                if (entry[0] == 4u) {
                    s32 amt = FUN_020849d4(entry);
                    g_tgt_extra = amt;
                    tgt_fmt_meseta(g_tgt_name, (int)sizeof(g_tgt_name), amt);
                    tgt_copy_clean(g_tgt_desc, (int)sizeof(g_tgt_desc), "Meseta dropped on the field.");
                } else {
                    char ibuf[32];
                    const char *desc;
                    s32 extra;
                    ibuf[0] = '\0';
                    if (FUN_0209ca8c(ibuf, entry) == 1) {
                        tgt_copy_clean(g_tgt_name, (int)sizeof(g_tgt_name), ibuf);
                    } else {
                        tgt_copy_clean(g_tgt_name, (int)sizeof(g_tgt_name), "Item");
                    }
                    desc = (const char *)FUN_0209e0b0(entry);
                    tgt_copy_clean(g_tgt_desc, (int)sizeof(g_tgt_desc), desc ? desc : "");
                    extra = FUN_overlay_4__0212b664(self, entry);
                    if (extra == 0 && entry[0] == 3u) {
                        extra = FUN_020849d4(entry);
                    }
                    g_tgt_extra = extra;
                }
            } else {
                tgt_clear_shadow();
            }
        } else if (mode == 2 && target != (void *)0) {
            /* Field Object (Warp, Switch, Container, Telepipe, etc.) */
            u32 oid = *(u32 *)((u8 *)target + 64);
            const char *txt = FUN_02033724(oid);
            g_tgt_mode = 2;
            g_tgt_attr = 0;
            g_tgt_extra = (s32)oid;
            tgt_copy_clean(g_tgt_name, (int)sizeof(g_tgt_name), txt ? txt : "Object");
            g_tgt_desc[0] = '\0';
        } else if (mode == 4) {
            /* NPC / Event / Interact prompt */
            void *m = FUN_0208f068();
            const char *txt = m ? FUN_0208efa8(m, FUN_02077d98(FUN_02077930()), 0, 36) : (const char *)0;
            g_tgt_mode = 4;
            g_tgt_attr = 0;
            g_tgt_extra = 0;
            tgt_copy_clean(g_tgt_name, (int)sizeof(g_tgt_name), txt ? txt : "Interact");
            g_tgt_desc[0] = '\0';
        } else {
            tgt_clear_shadow();
        }
    }
}

/* 0x0212b1f0: Reset cached target enemy record */
void FUN_overlay_4__0212b1f0(u8 *rec) {
    s32 i;

    rec[0] = 0u;
    *(s32 *)(rec + 0x14) = -1;
    *(s32 *)(rec + 0x18) = -1;
    *(s32 *)(rec + 0x1c) = -1;
    for (i = 0; i < 2; i++) {
        *(s32 *)(rec + 0x20 + i * 4) = 0;
    }
}

/* 0x0212b34c: Poll incoming chat message and copy into HUD state */
s32 FUN_overlay_4__0212b34c(u8 *self) {
    u8 msg_buf[0x10];
    u16 out_buf[10];
    s32 ret = 0;
    s32 res;

    out_buf[0] = 0u;
    out_buf[9] = 0u;
    (void)FUN_020c4434(msg_buf);
    res = FUN_0207386c(out_buf, msg_buf);
    if (res != 0) {
        s32 i;
        ret = 1;
        *(s32 *)(self + 0x40) = 0xe1 << 2;
        for (i = 0; i < 9; i++) {
            *(u16 *)(self + 0x1c + i * 2) = out_buf[i];
        }
        *(u16 *)(self + 0x2e) = out_buf[9];
        self[0x30] = msg_buf[0];
        self[0x31] = msg_buf[1];
        for (i = 0; i < 7; i++) {
            *(u16 *)(self + 0x32 + i * 2) = *(u16 *)(msg_buf + 2 + i * 2);
        }
        if (*(s32 *)(self + 0x18) == 0 || *(s32 *)(self + 0x18) != res) {
            *(s32 *)(self + 0x18) = res;
        }
    } else {
        if (*(s32 *)(self + 0x18) != 0) {
            *(u16 *)(self + 0x1c) = 0u;
            *(u16 *)(self + 0x2e) = 0u;
            FUN_020c4560(self + 0x30);
            FUN_overlay_4__0212b06c(self);
            *(s32 *)(self + 0x18) = 0;
        }
    }
    FUN_overlay_4__0212b864(self);
    return ret;
}

/* 0x0212b854: Clear chat banner buffer */
void FUN_overlay_4__0212b854(u8 *self) {
    *(u16 *)(self + 0x1c) = 0u;
    *(u16 *)(self + 0x2e) = 0u;
    FUN_020c4560(self + 0x30);
}

/* 0x0212b864: Tick chat banner display timer */
void FUN_overlay_4__0212b864(u8 *self) {
    s32 timer = *(s32 *)(self + 0x40);
    if (timer > 0) {
        *(s32 *)(self + 0x40) = timer - 1;
        return;
    }
    if (*(s32 *)(self + 0x18) != 0) {
        *(s32 *)(self + 0x40) = 0;
        *(s32 *)(self + 0x18) = 0;
        FUN_overlay_4__0212b854(self);
    }
}

/* 0x0211f1dc: Party member HP/PP bar gauge drawer.
 * Guard against values[0] == 0 (max_hp == 0 before remote peer's first stat sync),
 * which returns 0 on ARM9 hardware (__aeabi_uidiv) but traps in WASM i32.div_u. */
typedef struct { s32 xy[3][2]; } Hud011f1dcPositions;
typedef struct { u16 h[4]; s32 xy[2]; } Hud011f1dcDraw;
extern Hud011f1dcPositions DAT_overlay_4__0212d494;
extern void FUN_0208971c(void *, const void *);

void FUN_overlay_4__0211f1dc(s32 *self, u32 *values, s32 row) {
    s32 scaled, full, remainder, i;
    u32 current;
    Hud011f1dcDraw d;
    Hud011f1dcPositions positions;
    if (values[0] > 9999u) values[0] = 9999u;
    if (values[1] > values[0]) values[1] = values[0];
    current = values[1];
    scaled = (values[0] != 0u) ? (s32)((48u * ((current << 12) / values[0])) >> 12) : 0;
    if (self[10] >= 0) {
        if (scaled < self[10] - 2) {
            scaled = self[10] - 2;
            if (scaled < 0) scaled = 0;
        }
        if (scaled > self[10] + 3) {
            scaled = self[10] + 3;
            if (scaled > 48) scaled = 48;
        }
    }
    full = scaled / 8;
    remainder = scaled % 8;
    if (full == 0 && remainder == 0 && current != 0u) remainder = 1;
    if (scaled <= 0 && current == 0u) self[8] = 2;
    else if (scaled < 15) self[8] = 1;
    else self[8] = 0;
    if (self[8] != 2) {
        FUN_02071d0c(&d);
        positions = DAT_overlay_4__0212d494;
        FUN_0208971c(d.xy, positions.xy[row]);
        for (i = 0; i < full; i++) {
            d.h[0] = (self[8] == 1) ? 57u : 49u;
            FUN_020c32b4(&d, (u32)FUN_02077fec(FUN_02077f3c()));
            d.xy[0] += 32768;
        }
        if (remainder != 0) {
            d.h[0] = (u16)((self[8] == 1) ? (remainder + 49) : (remainder + 41));
            FUN_020c32b4(&d, (u32)FUN_02077fec(FUN_02077f3c()));
        }
    }
    self[10] = scaled;
}
