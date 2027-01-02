/* Native macOS port implementations for:
 *  - GameState 12: ov017 (Story Event cutscene -> transitions cleanly to next state)
 *  - GameState  1: ov004 (Dairon City / Field 3D Gameplay) + Ghidra-missed ARM9
 *    manager singleton initializers & SceneLandManager stage loader.
 */
#include "port_host_api.h"

/* ---- Shared ARM9 globals & functions ---- */
extern void *FUN_0200d16c(void);
extern int   FUN_0200d3a4(void *, int, int);
extern int   FUN_0200d42c(void *, int);
extern void *FUN_020ba894(u32);
extern void  FUN_020ba8ac(void *);
extern void  FUN_0200c394(void *, u32, u32, void (*)(void *), void (*)(void *));
extern void  FUN_02033b9c(void *);
extern void  FUN_02033be0(void *);
extern void  FUN_0203e6d8(int);
extern void  FUN_0203e70c(void);
extern int   FUN_0203e72c(void *, void *, int);
extern void  FUN_020be404(void);
extern void  FUN_020be428(void);
extern void *FUN_020be450(void);
extern void  FUN_020be480(void *);
extern void  FUN_02090ba8(void);
extern void  FUN_02090bd4(void);
extern void *FUN_02090c20(void);
extern void  FUN_02090c2c(void *);
extern void  FUN_02090dfc(void *);
extern void  FUN_02090e2c(void *, void *, int);
extern void  FUN_02091028(void *, u32);
extern void  FUN_02091040(void *);
extern void  FUN_020414c0(void);
extern void  FUN_020414e4(void);
extern void  FUN_02041574(void *, void *);
extern void  FUN_020427a4(void *);
extern void  FUN_0204285c(void *);
extern void  FUN_0204f298(void);
extern void  FUN_0204f2d4(void);
extern void *FUN_0204f3b8(void);
extern void  FUN_0204f3d4(void *);
extern void *FUN_0204a580(void);
extern void  FUN_0204a4f0(void *);
extern void  FUN_0205012c(void *);
extern void  FUN_0205013c(void *);
extern void  FUN_020506dc(void *, void *);
extern void *FUN_02070bfc(void);
extern void  FUN_02070c58(void *);
extern void  FUN_020718f8(void);
extern void *FUN_020718e0(void);
extern void  FUN_02071af8(void *);
extern void  FUN_02072a98(void);
extern void *FUN_02072af0(void);
extern void  FUN_02072b34(void *);
extern void  FUN_02072c20(void *, int, int);
extern void  FUN_02072fec(int);
extern void  FUN_020730a8(void);
extern int   FUN_02073434(void);
extern void  FUN_020743fc(void *, void *);
extern void  FUN_02077794(void *);
extern void *FUN_02077930(void);
extern void  FUN_020779b0(void *, void *);
extern void  FUN_02077a30(void *, void *);
extern void  FUN_02077a84(void *);
extern void  FUN_02077b64(void *);
extern void  FUN_02077d90(void *, int);
extern void  FUN_02077e34(void *, int, int, int);
extern void  FUN_02077e84(void *);
extern void  FUN_02077e9c(void *);
extern void *FUN_02077f3c(void);
extern void  FUN_02077fa4(void *);
extern void  FUN_02077ff0(void *);
extern void  FUN_02078064(void *);
extern void *FUN_020780f4(void);
extern void  FUN_02078180(void *);
extern void  FUN_02078184(void *);
extern int   FUN_02078188(void);
extern void *FUN_020781fc(void *);
extern int   FUN_020782b4(void *);
extern void  FUN_020783c0(void *, void *);
extern int   FUN_02078408(int, int);
extern void  FUN_020787c0(void *);
extern int   FUN_02078810(void);
extern void  FUN_02079120(void);
extern void  FUN_02079144(void);
extern void  FUN_0207935c(void *);
extern void  FUN_0207f40c(void *, int, int, int);
extern void  FUN_0207f418(void *);
extern void  FUN_02084be4(void *);
extern int   FUN_02084be8(void *);
extern int   FUN_02084c1c(void *);
extern void  FUN_02084e9c(void *);
extern void  FUN_02085090(void);
extern int   FUN_02085438(void);
extern void *FUN_0208546c(void);
extern void *FUN_020854f8(int);
extern void *FUN_0208555c(int);
extern int   FUN_020855fc(int);
extern void *FUN_020856f4(void *);
extern void  FUN_02085f0c(void *, void *, void *, void *, int);
extern void  FUN_02085fe0(void *, void *);
extern void *FUN_02086150(int);
extern void *FUN_02086e3c(void);
extern void *FUN_020870c4(void *);
extern int   FUN_02087138(void *);
extern void  FUN_0208772c(void);
extern void  FUN_02088634(void);
extern void  FUN_0208df20(void *);
extern void  FUN_0208e324(void *);
extern void  FUN_0208edf4(void);
extern int   FUN_0208ef48(void *, const void *, int);
extern void *FUN_0208f068(void);
extern int   FUN_02093d24(void *, void *, int);
extern void *FUN_02094258(void *, void *, int);
extern void *FUN_02094a8c(void *, int, void *, void *);
extern void *FUN_02096488(void);
extern void  FUN_02096754(void *);
extern void  FUN_020968e0(void *);
extern void  FUN_02096b98(void *);
extern void  FUN_02096c38(void *);
extern void *FUN_0209f170(void);
extern void  FUN_0209f290(void *);
extern void  FUN_0209f2e0(void *);
extern void  FUN_020a0ea0(void);
extern void  FUN_020a4b64(void);
extern void  FUN_020a4ba8(void);
extern void  FUN_020a5000(int);
extern void  FUN_020a53c8(void *);
extern void  FUN_020a9040(void);
extern void *FUN_020b07b0(void *);
extern void *FUN_020b08a0(void *);
extern void *FUN_020b3d04(void);
extern void  FUN_020b3d54(void *);
extern void  FUN_020b7530(void *);
extern void *FUN_020b77e4(void);
extern int   FUN_020bbf6c(u32);
extern void  FUN_020bce3c(void *);
extern void  FUN_020c133c(void *, u32);
extern u32   FUN_020c1a78(u32, int);
extern void *FUN_020c1fc8(void);
extern void  FUN_020c20ec(void *);
extern void  FUN_020c23bc(void *, const void *, int);
extern void  FUN_020c2d94(int, int, int);
extern int   FUN_020c2e14(int);
extern int   FUN_020c2e38(void);
extern int   FUN_020c4848(void);
extern void  FUN_020c4560(void *);
extern void  FUN_02030b2c(void *);
extern void  FUN_02031014(void *, void *);
extern void  FUN_02031144(void *, void *, u16);
extern int   FUN_02031240(void *, void *, u16 *, u32);
extern void  FUN_02031254(void *, void *, u16 *);
extern int   FUN_02032c80(void *, void *, u16 *);
extern void *FUN_02034b8c(void *, u32);
extern void  FUN_02037ff0(void *, const s32 *);
extern void *FUN_02034680(void *, const void *);
extern void  FUN_02031498(void *);
extern void  FUN_020314c4(void *);
extern void  FUN_02031560(void *, void *);
extern int   FUN_020315e8(void);
extern void  FUN_020316e8(void *, void *);
extern void *FUN_02031a74(void);
extern void  FUN_02031c14(void *);
extern void *FUN_02031c88(void *);
extern void  FUN_020325cc(void *);
extern void  FUN_02032838(void *, void *);
extern void  FUN_020328d8(void *);
extern void  FUN_020328f4(void *, void *, int);
extern void  FUN_02032974(void *);
extern void  FUN_020329e8(void *);
extern void  FUN_02032bfc(void *, void *, int);
extern int   FUN_02032cd0(void *);
extern void  FUN_02034528(void *, int, void *, int);
extern void *FUN_02034ba8(void *);
extern void  FUN_0203506c(void *);
extern void  FUN_02037a24(void *);
extern void  FUN_02038084(void *, u16);
extern void  FUN_02039068(void *, int);
extern int   FUN_0203ae60(void *);
extern void *FUN_0203c1bc(void *, int);
extern void *FUN_020403a0(void *);
extern int   FUN_0206d36c(void *, int *);
extern int   FUN_0206d45c(void *);
extern void  FUN_02072124(void *, int);

/* ov004 decompiled helpers */
extern void *FUN_overlay_4__0211fa28(void *);
extern void *FUN_overlay_4__0211fa60(void);
extern void *FUN_overlay_4__02129b7c(void *);
extern void  FUN_overlay_4__02129c00(void *, void *);
extern void *FUN_overlay_4__02129ed4(void);

/* ARM9 & ov004 data symbols */
extern u32   DAT_0211a42c[];
extern u8    DAT_0211a210[];
extern u8    DAT_020ec3ac[];
extern u8    DAT_020f6c34[];
extern u8    DAT_020f9310[];
extern u8    DAT_020f9998[];
extern u32   DAT_020f9aa8[];
extern u32   DAT_020fc958[];
extern void *DAT_02108c58;
extern void *DAT_02108c5c;
extern void *DAT_02108c64;
extern u32   DAT_02108c6c[];
extern void *DAT_02108c84;
extern void *DAT_02108cf0;
extern void *DAT_02108d04;
extern void *DAT_02108d08;
extern void *DAT_02108d0c[];
extern void *DAT_02108d64;
extern void *DAT_02108d68;
extern void *DAT_0210e240;
extern void *DAT_0210e24c;
extern void *DAT_0211a1f8;
extern u32   DAT_0211a200[];
extern void *DAT_0211a3b0;
extern u8    DAT_0211a3b8[];
extern u32   DAT_0211a3d4[];
extern u8    DAT_0211a51c[];
extern void *DAT_0211a52c;
extern u32   DAT_0211a570[];
extern u16   DAT_0211a5b8[];
extern void *DAT_0211a600;
extern void *DAT_0211a62c;

extern u8    DAT_overlay_4__0212e660[];
extern u8    DAT_overlay_4__0212e674[];
extern u8    DAT_overlay_4__0212e690[];
extern void *DAT_overlay_4__0212ecc0;
extern u8    DAT_overlay_4__0212ecc4[];
extern u32   DAT_overlay_4__02192cc4[];
extern void *DAT_overlay_4__02192cd8;
extern void *DAT_overlay_4__02197f28;

/* ============================================================================
 * ARM9 Story Event state helpers (0x02079338..0x020793ac) + GameState 12 (ov017)
 * ============================================================================ */
int FUN_02079338(void) {
    if (DAT_0211a42c[4] == 1u) {
        DAT_0211a42c[4] = 0u;
        return 0;
    }
    FUN_0207935c(DAT_0211a42c);
    return 1;
}
int FUN_0207937c(void) { return (int)DAT_0211a42c[1]; }
int FUN_02079394(void) { return (int)DAT_0211a42c[3]; }
int FUN_020793ac(void) { int old = (int)DAT_0211a42c[0]; DAT_0211a42c[0] = 0xffffffffu; return old; }
void *FUN_020793e4(u32 *self) {
    FUN_0207935c(self);
    self[5] = 0u;
    return self;
}

/* GameState 12 (ov017 Visual Novel Story Events) is implemented in port/shim/ov017_events.c */

/* ============================================================================
 * Ghidra-missed ARM9 gameplay manager wrappers & SceneLandManager state machine
 * ============================================================================ */
void FUN_020afde8(void) {}
void FUN_020afdec(void) {}
void FUN_020afdf0(void) {}
void FUN_02051c54(void *p) { (void)p; }
void FUN_02051c58(void *p) { (void)p; }

int FUN_02073060(int idx) {
    if (idx == 1) return (*(u32 *)(DAT_0211a210 + 32) != 0) ? 1 : 0;
    if (idx == 2) return (*(u32 *)(DAT_0211a210 + 36) != 0) ? 1 : 0;
    if (idx == 3) return (*(u32 *)(DAT_0211a210 + 40) != 0) ? 1 : 0;
    return 0;
}

void FUN_02033b8c(void) {
    FUN_02033b9c(DAT_020ec3ac);
}

void FUN_0203efa4(u32 idx, void *ptr) {
    if (idx < 4u) DAT_02108d0c[idx] = ptr;
}

void *FUN_02070b08(u8 *self) {
    int i;
    *(void **)(self + 0) = DAT_020f9998;
    for (i = 4; i < 48; i += 4) *(u32 *)(self + i) = 0;
    void *sub = FUN_020ba894(32);
    if (sub) FUN_020c133c(sub, 1024u);
    *(void **)(self + 24) = sub;
    return self;
}

void FUN_02070bb0(void) {
    if (!DAT_0211a1f8) {
        void *p = FUN_020ba894(48);
        if (p) p = FUN_02070b08((u8 *)p);
        DAT_0211a1f8 = p;
    }
}

void *FUN_020312d0(u32 *self) {
    self[0] = 0; self[1] = 0; self[2] = 0;
    self[3] = 0; self[4] = 0; self[5] = 0;
    DAT_02108c5c = self;
    return self;
}

void FUN_02031280(void) {
    if (!DAT_02108c5c) {
        void *p = FUN_020ba894(24);
        if (p) p = FUN_020312d0((u32 *)p);
        DAT_02108c5c = p;
    }
}

void *FUN_02030e34(u8 *self) {
    int i;
    *(void **)(self + 0) = DAT_020f6c34;
    for (i = 28; i < 60; i += 4) *(u32 *)(self + i) = 0;
    *(u32 *)(self + 60) = DAT_020fc958[0];
    *(u32 *)(self + 64) = DAT_020fc958[1];
    *(u32 *)(self + 68) = DAT_020fc958[2];
    *(u16 *)(self + 72) = 0;
    *(u32 *)(self + 76) = 0;
    DAT_02108c58 = self;
    for (i = 0; i < 6; i++) *(void **)(self + 4 + i * 4) = (void *)0;
    void *sub = FUN_020ba894(124);
    if (sub) sub = FUN_020403a0(sub);
    *(void **)(self + 40) = sub;
    return self;
}

void FUN_02030df0(void) {
    if (!DAT_02108c58) {
        void *p = FUN_020ba894(80);
        if (p) p = FUN_02030e34((u8 *)p);
        DAT_02108c58 = p;
    }
}

extern void FUN_0209c4f8(void *);
void FUN_02030f0c(u8 *self) {
    int i;
    *(u32 *)(self + 48) += 1u;
    for (i = 0; i < 6; i++) {
        void *e = *(void **)(self + 4 + i * 4);
        if (e) FUN_02030b2c(e);
    }
    if (*(void **)(self + 28)) FUN_0208df20(*(void **)(self + 28));
    if (*(void **)(self + 32)) FUN_0208e324(*(void **)(self + 32));
    if (*(void **)(self + 36)) FUN_0209c4f8(*(void **)(self + 36));
}

void FUN_02030f54(u8 *self) {
    u8 *land = (u8 *)DAT_02108d64;
    if (land) FUN_02031014(self, *(void **)(land + 12));
    *(u32 *)(self + 48) = 0;
}

void *FUN_02050534(u8 *self) {
    int i, j;
    FUN_0200c394(self, 3, 24, FUN_0205012c, FUN_0205013c);
    *(u32 *)(self + 84) = 0xffffffffu;
    DAT_0210e240 = self;
    for (i = 0; i < 4; i++) {
        u8 *row = self + i * 14;
        for (j = 0; j < 2; j++) *(u16 *)(row + 88 + j * 2) = 0xffffu;
        for (j = 0; j < 2; j++) *(u16 *)(row + 92 + j * 2) = 0xffffu;
        for (j = 0; j < 3; j++) *(u16 *)(row + 96 + j * 2) = 0xffffu;
    }
    for (i = 0; i < 5; i++) *(u16 *)(self + 72 + i * 2) = 0xffffu;
    void *tex_mgr = FUN_0208f068();
    if (tex_mgr) {
        *(int *)(self + 84) = FUN_0208ef48(tex_mgr, *(const void **)DAT_020f9310, 7);
    }
    return self;
}

void FUN_020504ec(void) {
    if (!DAT_0210e240) {
        void *p = FUN_020ba894(144);
        if (p) p = FUN_02050534((u8 *)p);
        DAT_0210e240 = p;
    }
}

void FUN_020334b8(void) { FUN_020504ec(); }

void FUN_020334f0(void *stage_info) {
    DAT_02108c6c[0] = 0;
    DAT_02108c6c[1] = 0;
    DAT_0211a5b8[0] = 27;
    if (DAT_0210e240) FUN_020506dc(DAT_0210e240, stage_info);
    DAT_0211a570[0] = 0;
    FUN_0208edf4();
}

void FUN_02034b30(void) {
    if (!DAT_02108cf0) {
        void *p = FUN_020ba894(8);
        if (p) p = FUN_02034ba8(p);
        DAT_02108cf0 = p;
    }
}

void *FUN_02041b3c(u8 *land_mgr) {
    u8 *p = *(u8 **)(land_mgr + 4);
    if (!p) return (void *)0;
    u8 *q = *(u8 **)p;
    if (!q) return (void *)0;
    return q + 40;
}

void FUN_02034c24(u8 *obj_mgr, void *stage_info) {
    if (*(void **)(obj_mgr + 4)) FUN_0203506c(*(void **)(obj_mgr + 4));
    if (*(void **)(obj_mgr + 0)) FUN_02037a24(*(void **)(obj_mgr + 0));
    u8 *mgr3d = (u8 *)DAT_02108c84;
    if (!mgr3d) return;
    int cam_mode = 1;
    int sub_id = -1;
    if (FUN_0206d36c(stage_info, &sub_id)) {
        int arg = (sub_id == 2) ? 1 : ((sub_id == 3) ? 2 : 0);
        void *cam = *(void **)(mgr3d + 72);
        if (cam) FUN_02072124(cam, arg);
        cam_mode = 2;
    } else if (FUN_0206d45c(stage_info)) {
        u32 st = *(u32 *)stage_info;
        if (st == 1u) cam_mode = 5;
        else if (st == 2u || st == 5u || st == 6u || st == 7u) cam_mode = 7;
    }
    *(u32 *)(mgr3d + 100) = (u32)cam_mode;
    void *col = DAT_02108d64 ? FUN_02041b3c((u8 *)DAT_02108d64) : (void *)0;
    if (col) FUN_02034528(mgr3d, 2, col, 0);
}

extern void  FUN_020876c8(void);
extern void *FUN_02046ca4(void *, int, int);
extern void  FUN_02048578(void *, int);
extern int   FUN_0207f4b4(void *);
extern int   FUN_0207f45c(void *, void *);
extern void  FUN_02032dfc(void *, void *);
extern void  FUN_020b47c8(int, int, void *, void *);
extern void  FUN_0203666c(void *);
extern u8    DAT_0211aa74[];
extern u8    DAT_0211aa8c[];
extern u8    DAT_0211aa9e[];
extern void *DAT_0211a4e8;
extern s32   DAT_0211a448[];
extern s32   DAT_0211a498[];

/* 0x020b45fc: Telepipe interaction reticle init + town/field return-Telepipe respawn */
void FUN_020b45fc(void) {
    u32 desc[25];
    u32 stage_id = 0;
    void *reticle;
    FUN_0203666c(desc);
    desc[21] = 7u;
    reticle = FUN_02046ca4(desc, 5, 0);
    *(void **)(DAT_0211aa74 + 8) = reticle;
    if (reticle) FUN_02048578(reticle, 0);
    FUN_020316e8(&stage_id, (u8 *)DAT_02108c64 + 20);
    if (*(void **)(DAT_0211aa74 + 20) == (void *)0 && FUN_0207f4b4(DAT_0211aa9e)) {
        int mode = -1;
        s32 state[5];
        FUN_02032dfc(state, DAT_02108c64);
        if (FUN_0206d36c(state, &mode)) {
            if (mode == 1) {
                s32 *tp_pos = (s32 *)DAT_0211aa8c;
                s32 saved[3];
                s32 zero[3] = { 0, 0, 0 };
                saved[0] = tp_pos[0];
                saved[1] = tp_pos[1];
                saved[2] = tp_pos[2];
                FUN_020b47c8(*(s32 *)(DAT_0211aa74 + 36), (int)*(u16 *)(DAT_0211aa74 + 40), zero, DAT_0211aa9e);
                tp_pos[0] = saved[0];
                tp_pos[1] = saved[1];
                tp_pos[2] = saved[2];
            }
        } else if (FUN_0207f45c(DAT_0211aa9e, &stage_id)) {
            FUN_020b47c8(*(s32 *)(DAT_0211aa74 + 36), (int)*(u16 *)(DAT_0211aa74 + 40), DAT_0211aa8c, DAT_0211aa9e);
        }
    }
}

/* 0x0208086c -> 0x020807d8: Allocate 4x28B Photon Art / Charged Attack bullet-slot table (DAT_0211a4e8) */
void FUN_0208086c(void) {
    if (DAT_0211a4e8 == (void *)0) {
        u8 *p = (u8 *)FUN_020ba894(112u);
        if (p) {
            int i;
            for (i = 0; i < 4; i++) {
                u8 *rec = p + i * 28;
                *(u32 *)(rec + 0) = 0u;
                *(u32 *)(rec + 4) = 0u;
                rec[23] = 0xffu;
                rec[19] = 0xffu;
                rec[20] = 0u;
                rec[21] = 0u;
            }
        }
        DAT_0211a4e8 = p;
    }
}

/* 0x0207a228: Reset per-player effect/element slot table (0x0211a448 / 0x0211a498) */
void FUN_0207a228(void) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            DAT_0211a448[i * 5 + j] = -1;
            DAT_0211a498[i * 5 + j] = 0;
        }
    }
}

void FUN_0204f308(void *eff) {
    (void)eff;
    void *a = FUN_0204a580();
    if (a) FUN_0204a4f0(a);
    FUN_020b3d54(FUN_020b3d04());
    FUN_020b45fc();
    FUN_0208086c();
    FUN_020a9040();
    FUN_0207a228();
    a = FUN_0204a580();
    if (a) *(u32 *)((u8 *)a + 96) = 0;
}

/* 0x0204f338: EffectFacade::OnRoomReady — re-enables effect SFX (EffectManager+0x60 = 1)
 * after room transition fade-in completes (restores player weapon swing / PA / hit SFX). */
void FUN_0204f338(void *eff) {
    (void)eff;
    FUN_0208772c();
    FUN_020876c8();
    {
        void *a = FUN_0204a580();
        if (a) *(u32 *)((u8 *)a + 96) = 1u;
    }
}

void *FUN_0209f17c(u8 *self) {
    int i;
    *(u32 *)(self + 64) = 0;
    *(u16 *)(self + 68) = 0xffffu;
    *(u16 *)(self + 70) = 0xffffu;
    *(u16 *)(self + 72) = 0xffffu;
    *(u32 *)(self + 76) = 0;
    *(u32 *)(self + 80) = 0;
    *(u16 *)(self + 84) = 0;
    DAT_0211a62c = self;
    for (i = 0; i < 64; i++) self[i] = 0;
    return self;
}

void FUN_0209f120(void) {
    if (!DAT_0211a62c) {
        void *p = FUN_020ba894(88);
        if (p) p = FUN_0209f17c((u8 *)p);
        DAT_0211a62c = p;
    }
}

void FUN_0209f1b8(u8 *self) {
    FUN_0209f2e0(self);
    if ((*(u16 *)(self + 84) & 1u) == 0) {
        FUN_0209f290(self);
    }
}

void *FUN_02077f30(u32 *self) {
    self[0] = 0xffffffffu;
    self[1] = 0xffffffffu;
    self[2] = 0xffffffffu;
    return self;
}

void FUN_02077f48(void) {
    if (!DAT_0211a3b0) {
        void *p = FUN_020ba894(12);
        if (p) p = FUN_02077f30((u32 *)p);
        DAT_0211a3b0 = p;
    }
}

void FUN_02077da0(u8 *self, int v) { *(int *)(self + 280) = v; }

int FUN_02077e1c(u8 *self) {
    if (*(int *)(self + 292) == 1) {
        *(int *)(self + 292) = 0;
        return 1;
    }
    return 0;
}

void FUN_0207f428(u8 *dst, u8 a, u8 b, u8 c) {
    dst[0] = a; dst[1] = b; dst[2] = c;
}

void FUN_02082a54(u8 *self, int is_city) {
    if (is_city) {
        *(void **)(self + 0x418 + 212) = self + 0x418;
        *(u32 *)(self + 0x418 + 216) = *(u32 *)(self + 0x418 + 208);
        *(u32 *)(self + 0x418 + 220) = 0xffffffffu;
    } else {
        *(void **)(self + 0x4ec) = self;
        *(u32 *)(self + 0x4ec + 4) = *(u32 *)(self + 0x4ec - 220);
        *(u32 *)(self + 0x4ec + 8) = *(u32 *)(self + 0x4ec - 216);
    }
}

void FUN_02093d7c(void *stage_mgr) {
    u32 tmp[7];
    FUN_0207f40c(tmp, 0, 0, 0);
    FUN_02093d24(stage_mgr, tmp, 0);
}

int FUN_020786a8(void) {
    if (*(s32 *)(DAT_0211a3b8 + 20) >= 0) return 0;
    u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
    if (!slot) return 0;
    u8 *qinfo = slot + 0xd28;
    s32 qid = *(s32 *)(qinfo + 8);
    if (qid < 0) return 0;
    if (FUN_02084be8(DAT_0211a51c)) {
        int d = (qid / 100000) % 10;
        if (d != 1) {
            u32 saved_val = *(u32 *)(slot + 0xd3c);
            u8 pkt[24];
            FUN_020787c0(pkt);
            FUN_020783c0(pkt + 4, qinfo);
            pkt[20] |= 2u;
            FUN_020bce3c(pkt);
            if (FUN_02078408(qid, 0) && (s8)qinfo[12] == 2) {
                *(u32 *)(slot + 0xd3c) = saved_val;
            }
        }
    }
    return 1;
}

void FUN_02032874(u8 *stage_mgr) {
    u32 tmp[7];
    FUN_020328d8(tmp);
    if (FUN_020782b4(tmp)) {
        u8 *spawn = (u8 *)FUN_020781fc(tmp);
        if (spawn) {
            if (DAT_02108c58) FUN_02031144(DAT_02108c58, spawn, *(u16 *)(spawn + 12));
        } else {
            *(u32 *)(stage_mgr + 28) = tmp[6];
        }
        FUN_02093d24(stage_mgr, tmp, 0);
    } else if (FUN_02078810()) {
        FUN_02093d7c(stage_mgr);
    } else {
        FUN_020786a8();
        FUN_02093d7c(stage_mgr);
    }
}

void FUN_0203286c(u8 *stage_mgr) { FUN_02032874(stage_mgr); }

extern void *FUN_02031c74(void *);
extern void  FUN_020966dc(void *, int);
extern void  FUN_02096948(void *);
extern void  FUN_02096920(void *, int);
void         FUN_02084f1c(void);
void         FUN_02096a24(u8 *self);
void         FUN_020851d8(void);
static void *g_npc_synced_quest = (void *)0;

/* Mark active quest's mandatory story partners (disabled=={0,0}) in npc_m+36/+38
 * matching retail ov012 FUN_overlay_12__021225b0 + FUN_overlay_12__02122904 so
 * FUN_020965cc registers them with flag=0 (visible active ally) instead of hidden
 * type=1, and FUN_02096a24 activates their AI on stage entry (#96/#97). */
static void psz_npc_mark_mandatory_party(u8 *npc_m) {
    typedef struct { s32 lo, hi; s8 disabled[2]; s8 ids[3]; s8 pad[3]; } PartyRule;
    u8 *record;
    u8 *sm;
    u8 *pdata;
    int level, rcount, i, j;
    const PartyRule *rule;
    if (!npc_m) return;
    record = (u8 *)FUN_02031c74(FUN_02031a74());
    if (!record) return;
    sm = (u8 *)FUN_02086e3c();
    pdata = (sm && FUN_02087138(sm) != 0) ? (u8 *)FUN_020870c4(sm) : (u8 *)0;
    level = pdata ? *(s32 *)(pdata + 0xd38) : 0;
    rcount = (int)record[0x3b];
    rule = *(const PartyRule **)(record + 0x40);
    if (!rule) return;
    for (i = 0; i < rcount; i++, rule++) {
        if (rule->disabled[0] == 0 && rule->disabled[1] == 0) {
            int lo_ok = (rule->lo < 0 || rule->lo <= level);
            int hi_ok = (rule->hi < 0 || level <= rule->hi);
            if (lo_ok && hi_ok) {
                for (j = 0; j < 3; j++) {
                    int id = (int)rule->ids[j];
                    if (id >= 0 && id < 5) {
                        FUN_02096920(npc_m, id);
                    }
                }
            }
        }
    }
}

extern void  FUN_02032a9c(void *, void *);
void FUN_020964c8(u8 *self) {
    if (FUN_02084be8(DAT_0211a51c)) {
        FUN_020968e0(self);
        *(u32 *)(self + 0) = 1u;
        FUN_02096b98(self);
        FUN_02096c38(self);
    }
}

/* Atomically apply Single-Screen Guild Counter NPC party selection (#94/#96/#97):
 * clears existing party NPCs, marks mandatory story partners + optional picks in
 * npc_m+36/+38 (matching retail FUN_overlay_12__02122904), spawns slots via
 * FUN_02096b98 + FUN_02096c38, and instantiates 3D NPC actors via FUN_02084f1c(). */
void psz_npc_party_apply(const s32 *opt_ids, int opt_cnt) {
    u8 *npc_m;
    int i;
    if (!FUN_02084be8(DAT_0211a51c)) return;
    npc_m = (u8 *)FUN_02096488();
    g_npc_synced_quest = FUN_02031c74(FUN_02031a74());
    if (!npc_m || *(s32 *)npc_m == 0) return;
    while (*(s32 *)(npc_m + 4) > 0) {
        s32 prev_id = *(s32 *)(npc_m + 12);
        FUN_020966dc(npc_m, prev_id);
    }
    FUN_02096948(npc_m);
    psz_npc_mark_mandatory_party(npc_m);
    for (i = 0; i < opt_cnt && i < 3; i++) {
        if (opt_ids[i] >= 0 && opt_ids[i] < 5) {
            FUN_02096920(npc_m, (int)opt_ids[i]);
        }
    }
    FUN_02096b98(npc_m);
    FUN_02096c38(npc_m);
    FUN_02084f1c();
    FUN_02091040(FUN_02090c20());
    if (DAT_02108c64 && (s8)((u8 *)DAT_02108c64)[20] == 1) {
        FUN_02096a24(npc_m);
        FUN_020851d8();
    }
}

void FUN_020964a0(void) {
    if (DAT_0211a600) FUN_020964c8((u8 *)DAT_0211a600);
}

void FUN_02032734(u32 *out_id, u8 *stage_mgr, int flag) {
    FUN_02032838(stage_mgr + 12, stage_mgr + 20);
    FUN_02032838(stage_mgr + 20, stage_mgr + 16);
    FUN_0207f418(stage_mgr + 16);
    s8 area = (s8)stage_mgr[21];
    s8 block = (s8)stage_mgr[22];
    if ((s8)stage_mgr[20] == 1) {
        void *q = FUN_02031c88(FUN_02031a74());
        if (q) {
            u32 pair[2];
            FUN_02094258(pair, q, area);
            *(u32 *)(stage_mgr + 56) = pair[0];
            *(u32 *)(stage_mgr + 60) = pair[1];
        } else {
            *(u32 *)(stage_mgr + 56) = 0;
            *(u32 *)(stage_mgr + 60) = 1;
            FUN_0207f428(stage_mgr + 20, 0, 0, 1);
            area = (s8)stage_mgr[21];
            block = (s8)stage_mgr[22];
            *(u32 *)(stage_mgr + 32) = 1;
            if (DAT_02108c58) *(u32 *)((u8 *)DAT_02108c58 + 76) = 0;
        }
    } else {
        *(u32 *)(stage_mgr + 56) = 0;
        *(u32 *)(stage_mgr + 60) = 1;
    }
    if (flag && FUN_02032cd0(stage_mgr)) {
        FUN_02078180(FUN_020780f4());
        FUN_020328f4(stage_mgr, stage_mgr + 56, area);
        FUN_02078184(FUN_020780f4());
    }
    if (*(void **)(stage_mgr + 0)) {
        FUN_02082a54(*(u8 **)(stage_mgr + 0), ((s8)stage_mgr[20] == 0) ? 1 : 0);
    }
    {
        u32 info[5];
        FUN_02032bfc(info, stage_mgr, block);
        *(u32 *)(stage_mgr + 36) = info[0];
        *(u32 *)(stage_mgr + 40) = info[1];
        *(u32 *)(stage_mgr + 44) = info[2];
        *(u32 *)(stage_mgr + 48) = info[3];
        *(u32 *)(stage_mgr + 52) = info[4];
    }
    *out_id = *(u32 *)(stage_mgr + 56);
}

void FUN_02031450(u32 *self, void *stage_id_ptr) {
    u32 next_state = 7;
    if (self[3] != 0) FUN_02031560(self, stage_id_ptr);
    if (self[4] != 0 && FUN_020315e8()) {
        u8 pkt[4] = { 1, 0, 7, 7 };
        FUN_020bce3c(pkt);
        self[1] = 900;
        next_state = 6;
    }
    self[0] = next_state;
}

int FUN_020789a4(int check_state) {
    int i;
    for (i = 0; i < 4; i++) {
        int st = FUN_020855fc(i);
        if ((u32)(st - 1) <= 1u) {
            if ((DAT_0211a3d4[i] & 32u) == 0) {
                if (!check_state) return 0;
                void *p = FUN_020856f4(FUN_020854f8(i));
                if (p && *(s8 *)p == 1) return 0;
            }
        }
    }
    return 1;
}

void FUN_02078a08(void) {
    int i;
    for (i = 0; i < 4; i++) DAT_0211a3d4[i] &= ~32u;
}

void FUN_02034010(u8 *mgr3d, s32 v) {
    *(s32 *)(mgr3d + 124) = v;
    *(u32 *)(mgr3d + 120) = ~1u;
}

void FUN_02072ce8(u8 *hud) {
    DAT_020f9aa8[0] = 0xffffffffu;
    DAT_0211a200[0] = 0;
    *(u32 *)(hud + 16) = 1;
    s32 cur = *(s32 *)(hud + 12);
    if (cur != -1) {
        if (cur == 14) *(s32 *)(hud + 12) = 0;
        FUN_02072c20(hud, *(s32 *)(hud + 12), 1);
        DAT_020f9aa8[0] = 0xffffffffu;
        DAT_0211a200[0] = 0;
    }
}

extern u8 g_arm9_mem[];
extern void *FUN_020ba918(u32 size);
extern void *FUN_02039230(void *self, void *profile, s32 slot_id, void *a, void *b);

/* 0x02075248 / 0x02075224: Remote multiplayer teammate 3D actor constructor & factory */
void *FUN_02075248(u8 *self, void *profile, s32 slot_id, void *a, void *b) {
    FUN_02039230(self, profile, slot_id, a, b);
    *(void **)(self + 0)   = (void *)(g_arm9_mem + (0x020f9fa4u - 0x02000000u));
    *(void **)(self + 32)  = (void *)(g_arm9_mem + (0x020f9fc0u - 0x02000000u));
    *(void **)(self + 240) = (void *)(g_arm9_mem + (0x020fa094u - 0x02000000u));
    *(u16 *)(self + 600) = 0;
    self[602] = 0;
    self[603] = 0;
    *(u32 *)(self + 256) = 0;
    *(u32 *)(self + 588) = 0;
    *(u32 *)(self + 592) = 0;
    *(u32 *)(self + 596) = 0;
    return self;
}

void *FUN_02075224(void *profile, s32 slot_id, void *a, void *b) {
    u8 *p = (u8 *)FUN_020ba918(604u);
    if (p) return FUN_02075248(p, profile, slot_id, a, b);
    return (void *)0;
}

void FUN_02084f1c(void) {
    u8 *pm = (u8 *)DAT_0211a52c;
    void *pl_mgr = DAT_02108d08;
    int i;
    if (!pm || !pl_mgr) return;
    {
        u32 tmp[1];
        FUN_020316e8(tmp, (u8 *)DAT_02108c64 + 20);
    }
    for (i = 0; i < 4; i++) {
        u8 *ent = pm + i * 148;
        s32 slot_id = *(s32 *)(ent + 136);
        if (slot_id == -1 || *(void **)(ent + 140) != (void *)0) continue;
        FUN_0203e72c(pl_mgr, ent + 4, slot_id);
        if (*(s32 *)(pm + 596) == slot_id) {
            void *pl = FUN_0203c1bc(ent + 4, slot_id);
            *(void **)(ent + 140) = pl;
            ent[148] = 1;
        } else if ((s8)DAT_0211a210[4] == 1) {
            void *pl = FUN_02094a8c(ent + 4, slot_id, ent + 104, ent + 120);
            *(void **)(ent + 140) = pl;
            ent[148] = 3;
        } else {
            /* Mode 2 / Mode 3 remote multiplayer teammate */
            void *pl = FUN_02075224(ent + 4, slot_id, ent + 104, ent + 120);
            *(void **)(ent + 140) = pl;
            ent[148] = 2;
            if (pl && *(u32 *)(pm + 784 + i * 4) == 1u) {
                void (**vt)(void *, void *) = *(void (***)(void *, void *))pl;
                if (vt && vt[36]) vt[36](pl, pm + 640 + i * 12);
            }
        }
        u8 *pl = *(u8 **)(ent + 140);
        if (pl) {
            *(u32 *)(pl + 248) |= 3u;
            if (ent[149] == 1) FUN_02039068(pl, 1);
        }
    }
    *(u32 *)(pm + 600) |= 1u;
}

void FUN_020851d8(void) {
    u8 *pm = (u8 *)DAT_0211a52c;
    int i, idx = 0;
    u8 hud_info[144];
    if (!pm) return;
    FUN_02077794(hud_info);
    *(int *)(hud_info + 132) = FUN_02085438() - 1;
    for (i = 0; i < 4; i++) {
        u8 *ent = pm + i * 148;
        u8 *pl = *(u8 **)(ent + 140);
        if (!pl || ent[149] == 1) continue;
        /* Guard against double-calling vt[33] if FUN_020851d8 is invoked mid-stage
         * (e.g. quest/party sync on a live field):
         * - Local player (ent[148] == 1, FUN_0203dbcc/FUN_0203de2c) owns pl+0x294.
         * - NPC/remote allies (ent[148] != 1, FUN_02094be0/FUN_0203b570) do NOT have f294
         *   (0x294 is inside NPC AI state sub[0x5c] and OOB on 604B remote teammates!);
         *   their stage-active state is pl+0xe0 (shadow effect) and bit 3 (0x8) of pl+248. */
        {
            int needs_init = (ent[148] == 1)
                ? (*(void **)(pl + 0x294) == (void *)0)
                : (*(void **)(pl + 0xe0) == (void *)0 && (*(u32 *)(pl + 248) & 8u) == 0u);
            if (needs_init) {
                void (**vt)(void *) = *(void (***)(void *))pl;
                if (vt && vt[33]) vt[33](pl);
            }
        }
        if (ent[148] == 1) continue;
        u8 *rec = hud_info + idx * 44;
        FUN_020c4560(rec + 28);
        FUN_020743fc(rec + 28, pl + 36);
        *(u32 *)(rec + 0) = *(u16 *)(pl + 92);
        *(u32 *)(rec + 4) = *(u16 *)(pl + 0x14e);
        *(u32 *)(rec + 8) = (*(u32 *)(rec + 8) & ~7u) | (*(u32 *)(pl + 252) & 7u);
        *(u32 *)(rec + 12) = *(u32 *)(pl + 252);
        idx++;
    }
    FUN_020779b0(FUN_02077930(), hud_info);
    FUN_02077a30(FUN_02077930(), hud_info);
    FUN_02077a84(FUN_02077930());
}

void FUN_0209a8cc(void);
void FUN_02096a24(u8 *self);

void FUN_02031754(void) {
    u8 *stage_mgr = (u8 *)DAT_02108c64;
    u32 info[5];
    u8 loc_stage[8];
    u32 pos[3];
    u16 rot = 0;
    info[0] = *(u32 *)(stage_mgr + 36);
    info[1] = *(u32 *)(stage_mgr + 40);
    info[2] = *(u32 *)(stage_mgr + 44);
    info[3] = *(u32 *)(stage_mgr + 48);
    info[4] = *(u32 *)(stage_mgr + 52);

    FUN_020b7530(FUN_020b77e4());
    FUN_02032974(stage_mgr);
    if (DAT_02108d64) FUN_02041574(DAT_02108d64, info);
    if (DAT_02108cf0) FUN_02034c24((u8 *)DAT_02108cf0, info);
    FUN_0204f308(FUN_0204f3b8());
    FUN_020334f0(info);
    FUN_overlay_4__02129c00(FUN_overlay_4__02129ed4(), info);
    FUN_0209a8cc();
    if (DAT_02108c58) FUN_02030f54((u8 *)DAT_02108c58);
    *(u32 *)(stage_mgr + 32) = 0xffffffffu;
    if (DAT_02108d68) FUN_0204285c(DAT_02108d68);
    {
        void *m = FUN_0209f170();
        if (m) FUN_0209f1b8((u8 *)m);
    }
    FUN_02084f1c();
    {
        void *m = FUN_02096488();
        if (m) FUN_02096a24((u8 *)m);
    }
    FUN_020316e8(loc_stage, stage_mgr + 20);
    FUN_02085fe0(FUN_0208546c(), loc_stage);
    FUN_020851d8();

    pos[0] = DAT_020fc958[0];
    pos[1] = DAT_020fc958[1];
    pos[2] = DAT_020fc958[2];
    if (DAT_02108d04) {
        u8 *pl = (u8 *)DAT_02108d04;
        *(u32 *)(pl + 0x250) |= 1u;
        if (DAT_02108c58) FUN_02031240(DAT_02108c58, pos, &rot, 0u);
        /* Defensive spawn-bounds & floor-collision guard (#98/#70):
         * if a stale/missing spawn dropped the player inside geometry or off-floor
         * (e.g. inside a rock in Dairon City), recover using the stage's default safe spawn! */
        {
            s32 ppos[3];
            ppos[0] = *(s32 *)(pl + 0x9c);
            ppos[1] = *(s32 *)(pl + 0xa0);
            ppos[2] = *(s32 *)(pl + 0xa4);
            if (!FUN_02034b8c(ppos, 256u) || ppos[1] < -8192 || ppos[1] > 16384) {
                s32 safe_pos[3] = { 0, 0, 0 };
                u16 safe_rot = rot;
                int got_safe = 0;
                if (DAT_02108c58) {
                    FUN_02031254(DAT_02108c58, safe_pos, &safe_rot);
                    if (FUN_02034b8c(safe_pos, 256u)) got_safe = 1;
                }
                if (!got_safe && FUN_02032c80(stage_mgr, safe_pos, &safe_rot)) {
                    if (FUN_02034b8c(safe_pos, 256u)) got_safe = 1;
                }
                if (got_safe) {
                    FUN_02037ff0(pl, safe_pos);
                    FUN_02034680(pl + 168, FUN_02034680(pl + 180, pl + 156));
                    pos[0] = (u32)safe_pos[0];
                    pos[1] = (u32)safe_pos[1];
                    pos[2] = (u32)safe_pos[2];
                    rot = safe_rot;
                }
            }
        }
        FUN_02038084(pl, rot);
    }
    if (DAT_02108c84) {
        u8 *mgr3d = (u8 *)DAT_02108c84;
        FUN_020316e8(loc_stage, stage_mgr + 20);
        FUN_02034010(mgr3d, ((s8)loc_stage[0] == 0) ? 0 : -1);
        void *cam = *(void **)(mgr3d + 64 + (*(u32 *)(mgr3d + 100)) * 4);
        if (cam) {
            void (**vt)(void *, u32, u32, u32, u32) = *(void (***)(void *, u32, u32, u32, u32))cam;
            if (vt && vt[12]) vt[12](cam, (u32)rot, pos[0], pos[1], pos[2]);
        }
        *(u32 *)(mgr3d + 36) |= 1u;
    }
    FUN_02090e2c(FUN_02090c20(), info, (s8)stage_mgr[22]);
    FUN_020a0ea0();
    {
        void *hud = FUN_02072af0();
        if (hud) FUN_02072ce8((u8 *)hud);
    }
}

void FUN_020318e8(void) {
    int i;
    for (i = 0; i < 4; i++) {
        void *pl = FUN_0208555c(i);
        if (!pl) continue;
        int (**vt_get)(void *) = *(int (***)(void *))pl;
        if (vt_get && vt_get[16]) {
            int st = vt_get[16](pl);
            if (st == 1 || st == 3) {
                void (**vt_go)(void *) = *(void (***)(void *))pl;
                if (vt_go && vt_go[34]) vt_go[34](pl);
            }
        }
    }
    FUN_0204f338(FUN_0204f3b8());
    if (DAT_02108c64) FUN_020329e8(DAT_02108c64);
}

void FUN_020312e8(u32 *self) {
    u32 stage_id = 0;
    switch (self[0]) {
    case 0:
        break;
    case 1:
        FUN_02031498(self);
        break;
    case 2:
        if (FUN_020c2e14(1) && FUN_020c2e14(2)) {
            self[0] = 3;
        }
        break;
    case 3:
        FUN_020314c4(self);
        self[1] = 0;
        self[0] = 4;
        break;
    case 4:
        if ((s32)(--self[1]) < 0) self[0] = 5;
        break;
    case 5:
        FUN_02032734(&stage_id, (u8 *)DAT_02108c64, (int)self[4]);
        FUN_02031450(self, &stage_id);
        break;
    case 6:
        if ((s32)(--self[1]) < 0 || FUN_020789a4((int)self[5])) {
            self[0] = 7;
            FUN_02078a08();
        }
        break;
    case 7:
        FUN_02031754();
        self[2] = 1;
        self[1] = 5;
        self[0] = 8;
        break;
    case 8:
        if ((s32)(--self[1]) < 0) {
            FUN_020c2d94(1, 1, 0);
            self[0] = 9;
        }
        break;
    case 9:
        if (FUN_020c2e14(1)) self[0] = 10;
        break;
    case 10:
        FUN_020318e8();
        self[0] = 0;
        break;
    case 11:
        FUN_02031498(self);
        FUN_020314c4(self);
        self[0] = 0;
        break;
    default:
        break;
    }
}

/* ============================================================================
 * GameState 1: ov004 (Dairon City / Field 3D Gameplay)
 *   Enter  = FUN_overlay_4__0211e640
 *   Update = FUN_overlay_4__0211e8d8
 *   Exit   = FUN_overlay_4__0211ea30
 * ============================================================================ */
int FUN_overlay_4__0211e890(const u32 *bits, int idx) {
    if (idx < 0 || idx >= 256) return 0;
    return (bits[idx >> 5] & (1u << (idx & 31))) ? 1 : 0;
}

void *FUN_overlay_4__0211eb74(u32 *self) {
    self[0] = 0xffffffffu;
    FUN_020c20ec(FUN_020c1fc8());
    FUN_020c23bc(FUN_020c1fc8(), DAT_overlay_4__0212e660, 2);
    void *hud = FUN_02077930();
    if (!hud) return self;
    void *w = FUN_02077f3c();
    if (w) {
        FUN_02077fa4(w);
        FUN_02077ff0(w);
        FUN_02078064(w);
    }
    void *tm = FUN_0208f068();
    if (tm) {
        self[0] = (u32)FUN_0208ef48(tm, DAT_overlay_4__0212e674, 5);
        FUN_02077d90(hud, (int)self[0]);
        FUN_02077da0(hud, FUN_0208ef48(tm, DAT_overlay_4__0212e690, 6));
    }
    DAT_overlay_4__02192cc4[2] = 0;
    DAT_overlay_4__02192cc4[1] = 0;
    return self;
}

void FUN_overlay_4__0211ec84(void *self) {
    (void)self;
    /* Enable BG3 on Sub engine */
    {
        volatile u32 *dc_b = (volatile u32 *)0x04001000u;
        u32 v = *dc_b;
        u32 layers = ((v >> 8) & 0x1fu) | 8u;
        *dc_b = (v & 0xffffe0ffu) | (layers << 8);
    }
    FUN_02077e9c(FUN_02077930());
    if ((s32)DAT_overlay_4__02192cc4[1] < 20) {
        DAT_overlay_4__02192cc4[1] += 1u;
    }
    {
        u8 *hud = (u8 *)FUN_02072af0();
        if (hud && *(u32 *)(hud + 8) == 0 && FUN_020c2e38() == 1) {
            DAT_overlay_4__02192cc4[1] = 0;
        }
    }
    if (FUN_020bbf6c(4) && DAT_02108d04 && !FUN_0203ae60(DAT_02108d04) &&
        FUN_020c4848() && !FUN_020c2e38()) {
        u8 *hud = (u8 *)FUN_02072af0();
        u32 mode = hud ? *(u32 *)(hud + 8) : 0;
        if (mode == 0) {
            /* SELECT toggles live translucent Field Grid Map overlay without pausing gameplay! */
            extern void psz_toggle_field_map_overlay(void);
            psz_toggle_field_map_overlay();
        } else if (mode == 10 && (s32)DAT_overlay_4__02192cc4[1] >= 20) {
            FUN_020a5000(0);
            DAT_overlay_4__02192cc4[1] = 0;
        }
    }
    /* Dreamcast 4-Button Action Diamond top button (DS X / Xbox Y / PS Triangle / SFC X):
     * Tapping North in free-roam (when L lock-on isn't held) opens Visual Chat directly! */
    {
        extern int FUN_020bbfa8(u32);
        if (FUN_020bbf6c(0x400u) && !FUN_020bbfa8(0x200u) && !FUN_020bbfa8(0x100u) &&
            DAT_02108d04 && !FUN_0203ae60(DAT_02108d04) &&
            FUN_020c4848() && !FUN_020c2e38()) {
            u8 *hud = (u8 *)FUN_02072af0();
            u32 mode = hud ? *(u32 *)(hud + 8) : 0;
            if (mode == 0) {
                FUN_020a5000(0);
                DAT_overlay_4__02192cc4[1] = 0;
            }
        }
    }
}

void FUN_overlay_4__0211fa6c(void) {
    if (!DAT_overlay_4__02192cd8) {
        void *p = FUN_020ba894(44);
        if (p) p = FUN_overlay_4__0211fa28(p);
        DAT_overlay_4__02192cd8 = p;
    }
}

void FUN_overlay_4__02129e94(void) {
    if (!DAT_overlay_4__02197f28) {
        void *p = FUN_020ba894(804);
        if (p) p = FUN_overlay_4__02129b7c(p);
        DAT_overlay_4__02197f28 = p;
    }
}

void FUN_overlay_4__0211e640(void) {
    int i;
    psz_host_log((u32)(unsigned long)"[GameState 1: ov004 City/Field] ENTER");
    if ((s8)DAT_0211a210[4] == 0) {
        if (!FUN_02073060(1)) FUN_02072fec(1);
    }
    FUN_020a4b64();
    /* Enable BG0 (3D) in DISPCNT_A */
    {
        volatile u32 *dc_a = (volatile u32 *)0x04000000u;
        u32 v = *dc_a;
        u32 layers = ((v >> 8) & 0x1fu) | 1u;
        *dc_a = (v & 0xffffe0ffu) | (layers << 8);
    }
    FUN_02033b8c();
    FUN_0203e6d8(1);
    for (i = 0; i < 4; i++) {
        FUN_0203efa4((u32)i, DAT_overlay_4__0212ecc4 + (u32)i * (25u << 12));
    }
    FUN_020be404();
    FUN_02090ba8();
    FUN_02070bb0();
    FUN_02031280();
    FUN_020414c0();
    FUN_02030df0();
    FUN_020334b8();
    FUN_02034b30();
    FUN_0204f298();
    FUN_0209f120();
    FUN_02072a98();
    FUN_02077f48();
    {
        void *ctrl = FUN_020ba894(4);
        if (ctrl) ctrl = FUN_overlay_4__0211eb74((u32 *)ctrl);
        DAT_overlay_4__0212ecc0 = ctrl;
    }
    FUN_020718f8();
    FUN_02079120();
    FUN_overlay_4__0211fa6c();
    FUN_overlay_4__02129e94();
    FUN_02031c14(FUN_02031a74());
    if (DAT_02108c64) FUN_0203286c((u8 *)DAT_02108c64);
    FUN_020964a0();
    g_npc_synced_quest = FUN_02031c74(FUN_02031a74());

    if (FUN_02085438() == 0 && FUN_02087138(FUN_02086e3c())) {
        u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
        u32 flags = 0;
        u8 stage_bytes[4];
        if (FUN_overlay_4__0211e890((const u32 *)(slot + 0xd4c), 52)) flags |= 1u;
        if (*(s32 *)(slot + 0xd30) > 0) flags |= 2u;
        if (FUN_overlay_4__0211e890((const u32 *)(slot + 0xd4c), 41)) flags |= 4u;
        if (FUN_overlay_4__0211e890((const u32 *)(slot + 0xd4c), 42)) flags |= 8u;
        void *sm = FUN_02086e3c();
        FUN_02085f0c(slot, FUN_020b07b0(sm), FUN_020b08a0(sm), &flags, 0);
        if (DAT_02108c64) {
            u8 *st = (u8 *)DAT_02108c64 + 16;
            stage_bytes[0] = st[0]; stage_bytes[1] = st[1];
            stage_bytes[2] = st[2]; stage_bytes[3] = st[3];
            FUN_02085fe0(FUN_0208546c(), stage_bytes);
        }
    }
    FUN_02084f1c();
    FUN_02077b64(FUN_02077930());
    FUN_02072c20(FUN_02072af0(), 0, 0);
    FUN_020c1a78(1, -1);
    FUN_020c1a78(4, -1);
    FUN_020c1a78(72, -1);
    for (i = 0; i < 4; i++) {
        u8 *p = (u8 *)FUN_02086150(i);
        if (p && p[144] != 3 && p[41] < 34) {
            FUN_02091028(FUN_02090c20(), p[41]);
        }
    }
    if (FUN_02084be8(DAT_0211a51c)) {
        FUN_02091040(FUN_02090c20());
    }
    FUN_02090dfc(FUN_02090c20());
    FUN_020afde8();
    if (DAT_0210e24c) FUN_02051c54(DAT_0210e24c);
}

void FUN_overlay_4__0211e8d8(void) {
    /* Key 9 / F9: replay Ending & Staff Roll (ov006 -> ending.zbb) anytime from City/Field */
    if (psz_host_debug_flags() & 4u) {
        extern u32 DAT_0211a42c[];
        DAT_0211a42c[0] = 8000u;
        DAT_0211a42c[1] = 8000u;
        DAT_0211a42c[3] = 1u;
        FUN_0200d3a4(FUN_0200d16c(), 13, 1);
        return;
    }
    if (DAT_02108c5c) FUN_020312e8((u32 *)DAT_02108c5c);
    if (DAT_02108c58) FUN_02030f0c((u8 *)DAT_02108c58);
    if (DAT_02108d68) FUN_020427a4(DAT_02108d68);
    {
        void *e = FUN_0204f3b8();
        if (e) FUN_0204f3d4(e);
    }
    {
        void *bgm_seq = FUN_02070bfc();
        if (bgm_seq) FUN_02070c58(bgm_seq);
    }
    FUN_02090c2c(FUN_02090c20());
    if (DAT_02108c64) FUN_020325cc(DAT_02108c64);
    {
        void *b = FUN_020be450();
        if (b) FUN_020be480(b);
    }
    {
        void *m = FUN_020718e0();
        if (m) FUN_02071af8(m);
    }
    {
        void *cur_q = FUN_02031c74(FUN_02031a74());
        if (cur_q != g_npc_synced_quest) {
            g_npc_synced_quest = cur_q;
            if (cur_q && FUN_02084be8(DAT_0211a51c)) {
                u8 *npc_m = (u8 *)FUN_02096488();
                if (npc_m && *(s32 *)npc_m != 0) {
                    int on_field = (DAT_02108c64 && (s8)((u8 *)DAT_02108c64)[20] == 1);
                    if (!on_field) {
                        psz_npc_mark_mandatory_party(npc_m);
                    }
                    FUN_02096b98(npc_m);
                    FUN_02096c38(npc_m);
                    if (on_field) {
                        FUN_02032a9c(DAT_02108c64, (s8 *)DAT_02108c64 + 20);
                    }
                    FUN_02084f1c();
                    FUN_02091040(FUN_02090c20());
                    if (on_field) {
                        FUN_02096a24(npc_m);
                        FUN_020851d8();
                    }
                }
            }
        }
        void *m = FUN_02096488();
        if (m) FUN_02096754(m);
    }
    {
        extern int  psz_inline_shop_cam_active(void);
        extern void psz_inline_shop_tick(void);
        extern int  psz_inline_npc_active(void);
        extern void psz_inline_npc_tick(void);
        if (psz_inline_shop_cam_active()) {
            psz_inline_shop_tick();
        } else if (psz_inline_npc_active()) {
            psz_inline_shop_tick(); /* drains post-exit cooldown */
            psz_inline_npc_tick();
        } else {
            psz_inline_shop_tick(); /* drains post-exit cooldown */
            psz_inline_npc_tick();  /* drains post-exit cooldown */
            {
                void *h = FUN_02072af0();
                if (h) FUN_02072b34(h);
            }
            if (DAT_overlay_4__0212ecc0) FUN_overlay_4__0211ec84(DAT_overlay_4__0212ecc0);
            {
                extern void FUN_overlay_4__0211fb08(void *);
                void *ap = FUN_overlay_4__0211fa60();
                if (ap) FUN_overlay_4__0211fb08(ap);
            }
        }
    }
    FUN_0208772c();
    FUN_02088634();
    if (FUN_02073434()) {
        void *p = FUN_0208546c();
        if (FUN_02078188()) FUN_02084e9c(p);
        FUN_0200d3a4(FUN_0200d16c(), 6, 1);
        return;
    }
    if (FUN_02077e1c((u8 *)FUN_02077930())) {
        s8 mode = (s8)DAT_0211a210[4];
        if (mode >= 1 && mode <= 3) {
            void *p = FUN_0208546c();
            if (FUN_02078188()) FUN_02084e9c(p);
            FUN_0200d3a4(FUN_0200d16c(), 18, 1);
        }
    }
    FUN_02077e84(FUN_02077930());
    FUN_020afdec();
}

/* ---- Complete ov004 Exit teardown helpers (exact ROM mirrors of ov004 Enter) ---- */
extern void  FUN_0200c4d4(void *, u32, u32, void (*)(void *));
extern void  FUN_0203208c(void *);
extern void  FUN_02035060(void *);
extern void  FUN_02037a18(void *);
extern void  FUN_02050210(void *);
extern void  FUN_020506bc(void *);
extern void  FUN_02070e50(void *);
extern void  FUN_02071948(void *);
extern void  FUN_02072bd0(void *, u32);
extern s32   FUN_02077da8(void *);
extern void  FUN_02077fcc(void *);
extern void  FUN_02078018(void *);
extern void  FUN_0207808c(void *);
extern void  FUN_0208efd4(void *, int);
extern void  FUN_02095e44(void);
extern void  FUN_020964f4(void *);
extern void  FUN_0209f1dc(void *);
extern void  FUN_020c242c(void *, int);
extern void  FUN_020c2624(void *, int *);

extern void *DAT_0211a1fc;
extern void *DAT_0211cef0;
extern u32   DAT_020fa284;
extern u32   DAT_020fa288;
extern u32   DAT_020fcb20;
extern u32   DAT_0211a3bc;
extern void *DAT_overlay_4__02197f24;

void FUN_02031438(u32 *self) {
    if (!self) return;
    self[0] = 11u;
    self[4] = 1u;
    self[3] = 1u;
    self[5] = 0u;
    FUN_020312e8(self);
}

void FUN_020312a4(void) {
    if (DAT_02108c5c) {
        void *p = DAT_02108c5c;
        FUN_02031438((u32 *)p);
        DAT_02108c5c = (void *)0;
        FUN_020ba8ac(p);
        DAT_02108c5c = (void *)0;
    }
}

void FUN_0209f144(void) {
    if (DAT_0211a62c) {
        void *p = DAT_0211a62c;
        FUN_0209f1dc(p);
        DAT_0211a62c = (void *)0;
        FUN_020ba8ac(p);
        DAT_0211a62c = (void *)0;
    }
}

void FUN_02034be0(u32 *self) {
    if (self[1]) {
        void *p = (void *)(unsigned long)self[1];
        FUN_02035060(p);
        FUN_020ba8ac(p);
        self[1] = 0u;
    }
    if (self[0]) {
        void *p = (void *)(unsigned long)self[0];
        FUN_02037a18(p);
        FUN_020ba8ac(p);
        self[0] = 0u;
    }
    DAT_02108cf0 = (void *)0;
}

void FUN_02034b54(void) {
    if (DAT_02108cf0) {
        void *p = DAT_02108cf0;
        FUN_02034be0((u32 *)p);
        FUN_020ba8ac(p);
        DAT_02108cf0 = (void *)0;
    }
}

void FUN_020505d4(u8 *self) {
    FUN_02095e44();
    FUN_02050210(self + 24);
    FUN_020506bc(self);
    if (*(s32 *)(self + 84) >= 0) {
        void *tm = FUN_0208f068();
        if (tm) FUN_0208efd4(tm, *(s32 *)(self + 84));
        *(s32 *)(self + 84) = -1;
    }
    DAT_0210e240 = (void *)0;
    FUN_0200c4d4(self, 3u, 24u, FUN_0205013c);
}

void FUN_02050510(void) {
    if (DAT_0210e240) {
        void *p = DAT_0210e240;
        FUN_020505d4((u8 *)p);
        FUN_020ba8ac(p);
        DAT_0210e240 = (void *)0;
    }
}

void FUN_020334c0(void) {
    FUN_02050510();
}

void FUN_02030e14(void) {
    if (DAT_02108c58) {
        void *p = DAT_02108c58;
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
        DAT_02108c58 = (void *)0;
    }
}

void FUN_020328ec(void *self) { (void)self; }

void FUN_02031c3c(void *self) {
    if (self) FUN_0203208c(self);
}

void FUN_02070bd4(void) {
    if (DAT_0211a1f8) {
        void *p = DAT_0211a1f8;
        FUN_02070e50(p);
        if (DAT_0211a1f8) {
            void (**vt)(void *) = *(void (***)(void *))DAT_0211a1f8;
            if (vt && vt[1]) vt[1](DAT_0211a1f8);
            DAT_0211a1f8 = (void *)0;
        }
    }
}

void FUN_020964b4(void) {
    if (DAT_0211a600) {
        FUN_020964f4(DAT_0211a600);
    }
}

void FUN_02072abc(void) {
    if (DAT_0211a200[1]) {
        u32 *h = (u32 *)(unsigned long)DAT_0211a200[1];
        FUN_02072bd0(h, h[2]);
    }
    if (DAT_0211a200[1]) {
        void *p = (void *)(unsigned long)DAT_0211a200[1];
        DAT_020fcb20 = 1u;
        DAT_0211a200[1] = 0u;
        FUN_020ba8ac(p);
        DAT_0211a200[1] = 0u;
    }
}

void FUN_overlay_4__0211fa90(void) {
    if (DAT_overlay_4__02192cd8) {
        FUN_020ba8ac(DAT_overlay_4__02192cd8);
        DAT_overlay_4__02192cd8 = (void *)0;
    }
}

void FUN_overlay_4__02129ee0(void) {
    if (DAT_overlay_4__02197f28) {
        u8 *p = (u8 *)DAT_overlay_4__02197f28;
        *(s32 *)(p + 800) = -1;
        FUN_020ba8ac(p);
        DAT_overlay_4__02197f28 = (void *)0;
    }
}

void FUN_02071990(u8 *self) {
    int i;
    if (!self) return;
    if (*(s32 *)(self + 644) == 1) {
        FUN_020c2624(FUN_020c1fc8(), (int *)(self + 640));
    }
    for (i = 0; i < 20; i++) {
        FUN_02071948(self + i * 32);
    }
}

void FUN_0207196c(void) {
    if (DAT_0211a1fc) {
        FUN_02071990((u8 *)DAT_0211a1fc);
        FUN_020ba8ac(DAT_0211a1fc);
        DAT_0211a1fc = (void *)0;
    }
}

void FUN_020c6434(u32 *self) {
    if (self && self[1]) {
        DAT_020fa288 = 0xffffffffu;
        DAT_0211a3bc = 0u;
        DAT_020fa284 = 0xffffffffu;
    }
}

void FUN_020c648c(void) {
    if (DAT_0211cef0) {
        FUN_020c6434((u32 *)DAT_0211cef0);
        FUN_020ba8ac(DAT_0211cef0);
        DAT_0211cef0 = (void *)0;
    }
}

void FUN_overlay_4__0212997c(void) {
    if (DAT_overlay_4__02197f24) {
        FUN_020ba8ac(DAT_overlay_4__02197f24);
        DAT_overlay_4__02197f24 = (void *)0;
    }
}

void FUN_overlay_4__0211ec0c(s32 *self) {
    FUN_020c648c();
    FUN_020c242c(FUN_020c1fc8(), 2);
    {
        void *f = FUN_02077f3c();
        if (f) {
            FUN_02077fcc(f);
            FUN_02078018(f);
            FUN_0207808c(f);
        }
    }
    FUN_020c20ec(FUN_020c1fc8());
    {
        void *g = FUN_02077930();
        if (g) {
            void *tm = FUN_0208f068();
            if (tm) {
                if (self && self[0] >= 0) {
                    FUN_0208efd4(tm, self[0]);
                    FUN_02077d90(g, -1);
                }
                s32 idx2 = FUN_02077da8(g);
                if (idx2 >= 0) {
                    FUN_0208efd4(tm, idx2);
                    FUN_02077da0(g, -1);
                }
            }
        }
    }
    FUN_overlay_4__0212997c();
}

void FUN_02077f6c(void) {
    if (DAT_0211a3b0) {
        void *p = DAT_0211a3b0;
        FUN_02077fcc(p);
        FUN_02078018(p);
        FUN_0207808c(p);
        FUN_020ba8ac(p);
        DAT_0211a3b0 = (void *)0;
    }
}

void FUN_overlay_4__0211ea30(void) {
    extern void psz_inline_shop_force_reset(void);
    extern void psz_inline_npc_close(void);
    psz_inline_shop_force_reset();
    psz_inline_npc_close();
    psz_host_log((u32)(unsigned long)"[GameState 1: ov004 City/Field] EXIT");
    if (DAT_02108c5c) FUN_02031438((u32 *)DAT_02108c5c);
    if (DAT_0210e24c) FUN_02051c58(DAT_0210e24c);
    FUN_020afdf0();
    FUN_02085090();
    *(volatile u16 *)0x04000060u &= 0xcfdfu;
    FUN_020312a4();
    FUN_0209f144();
    FUN_020414e4();
    FUN_02034b54();
    FUN_020334c0();
    FUN_02030e14();
    FUN_0204f2d4();
    if (DAT_02108c64) FUN_020328ec(DAT_02108c64);
    FUN_02031c3c(FUN_02031a74());
    FUN_02070bd4();
    FUN_02090bd4();
    FUN_020be428();
    FUN_020964b4();
    g_npc_synced_quest = (void *)0;
    FUN_02077e34(FUN_02077930(), 0, 0, 0);
    FUN_02072abc();
    FUN_overlay_4__0211fa90();
    FUN_overlay_4__02129ee0();
    FUN_0203e70c();
    FUN_0207196c();
    FUN_02079144();
    if (DAT_overlay_4__0212ecc0) {
        FUN_overlay_4__0211ec0c((s32 *)DAT_overlay_4__0212ecc0);
        FUN_020ba8ac(DAT_overlay_4__0212ecc0);
        DAT_overlay_4__0212ecc0 = (void *)0;
    }
    FUN_02077f6c();
    FUN_020c20ec(FUN_020c1fc8());
    if (DAT_02108c84) FUN_02033be0(DAT_02108c84);
    FUN_020a4ba8();
}

/* ============================================================================
 * ov004 HUD Mode callbacks (DAT_020f2610[19][4])
 * ============================================================================ */
extern int  FUN_020c2c80(void *);
extern int  FUN_020c247c(void *, const void *, int);
extern int  FUN_020c2608(void *, int);
extern void FUN_020144f0(void);
extern void FUN_02014714(void);
extern void FUN_020a5034(void);
extern void FUN_020a516c(void);
extern void FUN_020a5130(void);
extern void FUN_020b9cb0(void *, int);
extern void FUN_overlay_4__0211ef24(int);
extern void FUN_overlay_4__0212b904(int);
extern void FUN_overlay_4__021204d4(void);
extern void FUN_overlay_4__0212052c(void);
extern void FUN_overlay_4__0212b958(void);
extern u8   DAT_overlay_4__0212e6c4[];
extern u8   DAT_overlay_4__0212e738[];
extern u8   DAT_overlay_4__0212e75c[];
extern u8   DAT_overlay_4__02192cdc[];

extern void *FUN_overlay_4__0211ee84(void *);
void FUN_overlay_4__0211eecc(void *self) {
    FUN_overlay_4__0211ee84(self);
    FUN_020ba8ac(self);
}

void *FUN_overlay_4__0211f0e8(u8 *self) {
    FUN_020b9cb0(self, 0);
    *(void **)(self + 0) = DAT_overlay_4__0212e6c4;
    *(u32 *)(self + 32) = 0u;
    *(u32 *)(self + 36) = 0xffffffffu;
    *(u32 *)(self + 40) = 0xffffffffu;
    return self;
}

void FUN_overlay_4__021202ff(void) {
    /* Safe fallback for unimplemented HUD sub-modes: never softlock, return to Start Menu on B/Start */
    if (!FUN_020c2e38()) {
        if (FUN_020bbf6c(2u) || FUN_020bbf6c(8u)) {
            FUN_02072c20(FUN_02072af0(), 1, 1);
        }
    }
}

extern int   FUN_020bbfa8(u32);
extern int   FUN_0203cfe0(void *);
extern void  FUN_0203d010(void *);
extern int   FUN_020323fc(void *);
extern void *FUN_02079114(void);
extern void  FUN_02079160(void *, const s32 *, int, int, int, int, int, int, int);

void FUN_overlay_4__02120488(int x, int y, int dx, int dy) {
    void *qm = FUN_02031a74();
    if (!qm) return;
    s32 pos[2];
    pos[0] = (x + dx) << 12;
    pos[1] = (y + dy + 192) << 12;
    int val = FUN_020323fc(qm);
    void *num = FUN_02079114();
    FUN_02079160(num, pos, 0, 1, val, -1, -1, 8, 0);
}

extern void  FUN_overlay_4__0211f4a8(int);
extern void *FUN_overlay_4__0211f49c(void);
extern void  FUN_overlay_4__0211f4d4(void *);
extern void *FUN_overlay_4__0211fa60(void);
extern void  FUN_overlay_4__0211faac(void *);
extern void  FUN_overlay_4__02120130(void *, int);
extern void *FUN_overlay_4__0211ef18(void);
extern void  FUN_overlay_4__0211ef64(void *);
extern void  FUN_overlay_4__0212b004(int);
extern void *FUN_overlay_4__0212afdc(void);
extern void  FUN_overlay_4__0212b0a8(void *);
extern void *FUN_overlay_4__02129ed4(void);
extern void  FUN_overlay_4__02129b94(void *, int, int);
extern void  FUN_overlay_4__02129bb4(void *);
extern void *FUN_0205e0c4(void);
extern void  FUN_0206557c(u32, void *, s32);

void FUN_overlay_4__02120280(void) {
    /* Clear stale Sub-BG1 text tilemap entries left by Visual Chat (HUD[2]) or submenus
     * so overlapping Party/Target glyph tiles never ghost across the top-left HP/PP card. */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800);
    int h = FUN_020c247c(FUN_020c1fc8(), DAT_overlay_4__0212e75c, 2);
    *(int *)(DAT_overlay_4__0212e738 + 4) = h;
    *(u32 *)(DAT_overlay_4__02192cdc + 16) = 0;
    FUN_overlay_4__0211f4a8(h);
    {
        u8 *hp_hud = (u8 *)FUN_overlay_4__0211f49c();
        if (hp_hud) {
            *(s32 *)(hp_hud + 0x2c) = -1;
            *(s32 *)(hp_hud + 0x28) = -1;
        }
    }
    FUN_overlay_4__0211ef24(h);
    FUN_overlay_4__02120130(FUN_overlay_4__0211fa60(), h);
    FUN_overlay_4__0212b004(h);
    FUN_overlay_4__0212b904(h);
    FUN_overlay_4__02129b94(FUN_overlay_4__02129ed4(), 0xb1, 0x8f);
}

void FUN_overlay_4__021202e8(void) {
    u8 *st = DAT_overlay_4__02192cdc;
    if (*(u32 *)(st + 36) == 0) {
        if (FUN_020c2c80(*(void **)(st + 12))) {
            *(u32 *)(st + 36) = 1;
            FUN_overlay_4__02120280();
        }
        return;
    }
    if (*(u32 *)(st + 16) == 0) {
        int h = *(int *)(DAT_overlay_4__0212e738 + 4);
        if (h != -1) {
            void *ap = FUN_overlay_4__0211fa60();
            if (ap) FUN_overlay_4__0211faac(ap);
            if (!FUN_020c2608(FUN_020c1fc8(), h)) return;
            ap = FUN_overlay_4__0211fa60();
            if (!ap || *(u32 *)((u8 *)ap + 0x24) != 1u) return;
            FUN_020c2d94(2, 1, 0);
            *(u32 *)(st + 16) = 1;
            *(u32 *)(st + 20) = 0;
            {
                u8 *hp_hud = (u8 *)FUN_overlay_4__0211f49c();
                if (hp_hud) {
                    *(s32 *)(hp_hud + 0x2c) = -1;
                    *(s32 *)(hp_hud + 0x28) = -1;
                }
            }
        }
    }
    FUN_overlay_4__02129bb4(FUN_overlay_4__02129ed4());
    FUN_overlay_4__02120488(177, 143, 26, 33);
    FUN_overlay_4__021204d4();
    FUN_020144f0();
    FUN_overlay_4__0212b0a8(FUN_overlay_4__0212afdc());
    FUN_overlay_4__0212052c();
    FUN_overlay_4__0211f4d4(FUN_overlay_4__0211f49c());
    FUN_overlay_4__0211ef64(FUN_overlay_4__0211ef18());
    FUN_overlay_4__0212b958();
    FUN_02014714();

    /* Exact ROM Start-button & quick-menu handling (0x0212039e..0x02120478) */
    {
        u8 *player = (u8 *)DAT_02108d04;
        if (!player) return;
        if (*(s32 *)(st + 0) != 0) {
            s32 c = *(s32 *)(DAT_overlay_4__0212e738 + 0) - 1;
            *(s32 *)(DAT_overlay_4__0212e738 + 0) = c;
            if (c < 0) FUN_02072c20(FUN_02072af0(), 4, 1);
        }
        if (*(s32 *)(st + 8) != 0) {
            s32 c = *(s32 *)(DAT_overlay_4__0212e738 + 0) - 1;
            *(s32 *)(DAT_overlay_4__0212e738 + 0) = c;
            if (c < 0) FUN_02072c20(FUN_02072af0(), 5, 1);
        }
        if (*(s32 *)(st + 4) != 0) {
            s32 c = *(s32 *)(DAT_overlay_4__0212e738 + 0) - 1;
            *(s32 *)(DAT_overlay_4__0212e738 + 0) = c;
            if (c < 0) FUN_02072c20(FUN_02072af0(), 1, 1);
        }
        if (FUN_020c2e38()) return;
        if (!FUN_020bbf6c(8u)) return; /* START button */
        if (*(s32 *)(st + 4) != 0 || *(s32 *)(st + 0) != 0 || *(s32 *)(st + 8) != 0) return;
        if (!FUN_0203cfe0(player)) return;
        *(u32 *)(player + 0x250) |= 1u;
        FUN_0203d010(player);
        *(s32 *)(DAT_overlay_4__0212e738 + 0) = 4;
        if (FUN_020bbfa8(0x200u)) {
            *(s32 *)(st + 0) = 1;
        } else if (FUN_020bbfa8(0x100u)) {
            *(s32 *)(st + 8) = 1;
        } else {
            *(s32 *)(st + 4) = 1;
        }
    }
}

void FUN_overlay_4__02127568(void) {
    /* Clear stale HUD[0] Sub-BG1 tilemap entries so Party/Target text never bleeds into
     * the white Visual Chat drawing canvas. */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800);
    if (DAT_02108d04) {
        void (**vt)(void *) = *(void (***)(void *))DAT_02108d04;
        if (vt && vt[23]) vt[23](DAT_02108d04);
    }
    FUN_020a5034();
}

void FUN_overlay_4__02127584(void) { FUN_020a516c(); }
void FUN_overlay_4__0212758c(void) {
    FUN_020a5130();
    /* Clear Visual Chat's top-left Sub-BG1 status tilemap before returning to HUD[0]. */
    FUN_0206557c(0u, FUN_0205e0c4(), 0x800);
}

/* ============================================================================
 * Ghidra-missed ARM9 ctors/callbacks + Packet Handler callbacks (UNK_020f9b50)
 * ============================================================================ */
extern void FUN_020487c8(void *, u32);
extern void FUN_0204cfc0(void *);
extern void FUN_020b49dc(u32, int, int, u32);
extern void FUN_020a73a0(void *, int);
extern u8   DAT_0211a994[];

void FUN_02040b44(void *p) { (void)p; }

void FUN_020464a0(void *p) {
    if (p) {
        void (**vt)(void *) = *(void (***)(void *))p;
        if (vt && vt[1]) vt[1](p);
    }
}

void FUN_020487b0(u8 *p) {
    if (p && *(void **)(p + 48)) FUN_020487c8(*(void **)(p + 48), *(u16 *)(p + 276));
}

void FUN_02048c68(u8 *p) {
    if (p && *(void **)(p + 48)) FUN_020487c8(*(void **)(p + 48), *(u16 *)(p + 300));
}

void FUN_02049fe8(u8 *p) {
    if (p && *(void **)(p + 48)) FUN_020487c8(*(void **)(p + 48), *(u16 *)(p + 368));
}

void FUN_0204a47c(u8 *p) {
    if (p && *(void **)(p + 48)) FUN_020487c8(*(void **)(p + 48), *(u16 *)(p + 264));
}

/* 0x0205abc8: MTX_RotZ33 (used by FUN_0204cc5c for Mag shoulder rotation) */
void FUN_0205abc8(u32 *p, u32 sn, u32 cs) {
    p[0] = cs;
    p[1] = sn;
    p[2] = 0u;
    p[3] = 0u - sn;
    p[4] = cs;
    p[5] = 0u;
    p[6] = 0u;
    p[7] = 0u;
    p[8] = 4096u;
}

/* 0x02015dfc: NNS_G2dSetOamAffinePos — affine OAM position transform
 * (fixes rotated minimap room outline rendering at (0,0) instead of inside the radar box) */
extern u32 *DAT_02105718;
extern const u16 DAT_020ebe34[3][4];
extern const u16 DAT_020ebe1c[3][4];

u32 FUN_02015dfc(const s32 *matrix, u32 *sprite, const s32 *translation) {
    u32 v, mode, shape, size, width, height, x, y, nx, ny, state, wx, hy, result;
    int sx, sy;
    u64 total;

    v = *sprite;
    sx = (int)((v >> 16) & 511u);
    if (sx > 255) sx = (short)(sx | 0xff00);
    sy = (int)(v & 255u);
    if (sy > 127) sy = (short)(sy | 0xff00);
    x = (u32)sx << 12;
    y = (u32)sy << 12;

    mode = v & 0x300u;
    if (mode != 0x100u && mode != 0x300u) mode |= v & 0x30000000u;
    if (mode == 0x300u) {
        shape = (v >> 14) & 3u;
        size = v >> 30;
        width = DAT_020ebe34[shape][size];
        height = DAT_020ebe1c[shape][size];
        x += width << 11;
        y += height << 11;
    }

    total = (u64)((s64)matrix[2] * (s64)(int)y) + 4096ULL;
    total += (u64)((s64)matrix[0] * (s64)(int)x);
    nx = (u32)(total >> 12);

    total = (u64)((s64)matrix[3] * (s64)(int)y) + 4096ULL;
    total += (u64)((s64)matrix[1] * (s64)(int)x);
    ny = (u32)(total >> 12);

    state = DAT_02105718 ? DAT_02105718[1] : 0u;
    if (state) {
        v = *sprite;
        *sprite = (v & 0xc1fffcffu) | (state == 2u ? 0x300u : 0x100u);
    }

    v = *sprite;
    mode = v & 0x300u;
    if (mode != 0x100u && mode != 0x300u) mode |= v & 0x30000000u;
    shape = (v >> 14) & 3u;
    size = v >> 30;
    width = (u32)DAT_020ebe34[shape][size] >> 1;
    height = (u32)DAT_020ebe1c[shape][size] >> 1;
    wx = width << 12;
    hy = height << 12;
    nx += (u32)matrix[0] * width + (u32)matrix[2] * height - wx;
    ny += (u32)matrix[1] * width + (u32)matrix[3] * height - hy;
    if (mode == 0x300u) {
        nx -= wx;
        ny -= hy;
    }
    nx += (u32)translation[0];
    ny += (u32)translation[1];
    result = (*sprite & 0xfe00ff00u) | ((((u32)((int)nx >> 12)) & 511u) << 16) | (((u32)((int)ny >> 12)) & 255u);
    *sprite = result;
    return result;
}

/* 0x0204cc5c: Mag pre-render transform callback (updates Mag position behind owner's shoulder) */
extern int   FUN_0203a1a8(const void *, int);
extern void  FUN_020461f8(void *, int);
extern void  FUN_0205b16c(void *);
extern void  FUN_0205aa80(void *);
extern void *FUN_02078d5c(int);
extern void *FUN_0204daa8(int);
extern int   FUN_0204c7e4(const void *);
extern int   FUN_0204260c(void *, u32, void *, void *);
extern void  FUN_0205ab90(void *, u32, u32);
extern void  FUN_0205aed0(const void *, const void *, void *);
extern void  FUN_0204a8fc(void *, void *, void *, void *);
extern void  FUN_020197fc(const void *);
extern void  FUN_0206564c(const void *, void *);
extern void  FUN_02019784(void);
extern const s16 DAT_020ef83c[];
extern const s16 DAT_020f083c[];
extern u8    DAT_021057d8[];
extern u32   DAT_0210579c[];

void FUN_0204cc5c(u8 *s) {
    if (!s) return;
    if (*(void **)(s + 280)) FUN_0204cfc0(*(void **)(s + 280));
    {
        u8 key[4];
        int i;
        for (i = 0; i < 4; i++) key[i] = s[264 + i];
        if (!FUN_0203a1a8(key, 17)) return;
    }
    {
        s32 shift[3];
        s32 mtx43[12];
        s32 rot33[9];
        s32 dummy_mtx[12];
        s32 dummy_rot[9];
        s32 tmp_rot[9];
        s32 pos[3];
        u8 *owner;
        u8 *model;
        int bone, rot_bone, i;

        FUN_020461f8(shift, (int)(s8)s[0x10b]);
        FUN_0205b16c(mtx43);
        FUN_0205aa80(rot33);
        if (*(u32 *)((u8 *)FUN_0200d16c() + 12) == 8u) {
            owner = (u8 *)FUN_02078d5c(*(int *)(s + 0xe8));
        } else {
            owner = (u8 *)FUN_0204daa8(*(int *)(s + 0xe8));
        }
        if (!owner) return;
        model = *(u8 **)(owner + 0x8c);
        if (!model) return;
        bone = FUN_0204c7e4(s + 264);
        rot_bone = (bone == 2) ? 2 : 0;
        FUN_0204260c(model, (u32)bone, mtx43, dummy_rot);
        FUN_0204260c(model, (u32)rot_bone, dummy_mtx, rot33);
        if (rot_bone == 2) {
            FUN_0205aa80(tmp_rot);
            FUN_0205ab90(tmp_rot, (u32)(s32)DAT_020ef83c[0], (u32)(s32)DAT_020ef83c[1]);
            FUN_0205aed0(tmp_rot, rot33, rot33);
            FUN_0205aa80(tmp_rot);
            FUN_0205abc8(tmp_rot, (u32)(s32)DAT_020f083c[0], (u32)(s32)DAT_020f083c[1]);
            FUN_0205aed0(tmp_rot, rot33, rot33);
        }
        FUN_0204a8fc(pos, mtx43, rot33, shift);
        *(s32 *)(s + 0x5c) = pos[0];
        *(s32 *)(s + 0x60) = pos[1];
        *(s32 *)(s + 0x64) = pos[2];
        for (i = 0; i < 9; i++) ((s32 *)(s + 0x70))[i] = rot33[i];
        {
            s32 trans[3];
            trans[0] = *(s32 *)(s + 0x5c);
            trans[1] = *(s32 *)(s + 0x60);
            trans[2] = *(s32 *)(s + 0x64);
            FUN_020197fc(trans);
            FUN_0206564c(s + 0x70, DAT_021057d8);
            DAT_0210579c[0x1f] &= ~0xa4u;
            FUN_02019784();
        }
    }
}

void FUN_0206eae4(u8 *p) {
    if (p) FUN_020b49dc(*(u32 *)(p + 252), 4, (int)(s8)p[0x141], *(u32 *)(p + 212));
}

/* 0x0206ef60: Local player ranged / PA follow-up callback (1-arg for FUN_02039050 -> FUN_0203af64) */
void FUN_0206ef60(u8 *p) {
    if (!p) return;
    {
        u32 owner = *(u32 *)(p + 0xfc);
        int slot = (int)(s8)p[0x141];
        u32 flags = *(u32 *)(p + 0xf8);
        u32 speed = *(u32 *)(p + 0xd4);
        int mode = (flags & 0x80u) ? 8 : 3;
        FUN_020b49dc(owner, mode, slot, speed);
    }
}

/* 0x0206f054: Local player ranged / tech attack trigger callback (2-arg for FUN_0203af64) */
void FUN_0206f054(u8 *p, u32 unused) {
    (void)unused;
    if (!p) return;
    {
        u32 owner = *(u32 *)(p + 0xfc);
        int slot = (int)(s8)p[0x141];
        u32 flags = *(u32 *)(p + 0xf8);
        u32 speed = *(u32 *)(p + 0xd4);
        int mode = (flags & 0x80u) ? 5 : 0;
        FUN_020b49dc(owner, mode, slot, speed);
    }
}
/* 0x0206f2a8: Local & Remote Player Technique / Magic cast execution callback!
 * Dispatches all 22 retail techniques (Foie, Rafoie, Barta, Rabarta, Zonde, Razonde,
 * Grants, Gimegid, Megid, Resta, Anti, Shifta, Deband, Jellen, Zalure & charged casts),
 * spawns the effect/hitbox via FUN_02046d94, fires SFX via FUN_0204f044, and consumes PP. */
extern s32   FUN_0204dd54(s32, u32);
extern void *FUN_020384a4(void *, u32);
extern void  FUN_0204f044(void *, u32, void *);
extern void  FUN_0207a358(s32, s32, s32);
extern void  FUN_0203ab7c(void *);
extern void  FUN_0203666c(void *);
extern void  FUN_020345f0(s32 *, s32 *);
extern void *FUN_02046d94(void *, int, int);
extern void  FUN_0204df5c(s32, s32, s32, s32);
extern int   FUN_02085880(s32);
extern int   FUN_0203ae60(void *);
extern void *FUN_0208555c(s32);
extern void  FUN_0204a8c4(void *, void *, u32, int);
extern void  FUN_02049b4c(void *);
extern void  FUN_0207bb60(void *, s32, s32);
extern void  FUN_0207c4c0(void *);
extern void  FUN_02035408(void *, u32, u32, u32);

u32 g_psz_tech_exec_count = 0;

void FUN_0206f2a8(u8 *self) {
    s32 eff_id = 149;
    s32 sub_id = 0;
    s8 tech;
    s32 owner, tech_lv;
    if (!self) return;
    tech = (s8)self[320];
    switch (tech) {
    case 1:  eff_id = 16; break;
    case 2:  eff_id = 17; break;
    case 3:  eff_id = 18; break;
    case 4:  eff_id = 19; break;
    case 5:  eff_id = 20; break;
    case 6:  eff_id = 21; break;
    case 7:  eff_id = 22; break;
    case 8:  eff_id = 23; break;
    case 9:  eff_id = 24; break;
    case 10: eff_id = 25; break;
    case 12: eff_id = 12; sub_id = 2; break;
    case 14: eff_id = 12; sub_id = 3; break;
    case 16: eff_id = 12; sub_id = 0; break;
    case 18: eff_id = 12; sub_id = 1; break;
    case 20: eff_id = 13; sub_id = 0; break;
    case 22: eff_id = 13; sub_id = 1; break;
    default: eff_id = 149; break;
    }
    owner = *(s32 *)(self + 252);
    /* Retail ARM9 0x0206f348 passes (r0=owner, r1=tech) to FUN_0204dd54; without the
     * 2nd argument, FUN_0204dd54 receives kind=0 -> category=-1 -> returns 0 and skips
     * every spell VFX/hitbox/damage/heal in the game! */
    tech_lv = FUN_0204dd54(owner, (u32)(s32)tech);
    if (tech_lv > 0 && tech_lv <= 15) {
        g_psz_tech_exec_count++;
        u8 *part = (u8 *)FUN_020384a4(self, *(u32 *)(self + 208));
        u32 p8 = part ? (u32)part[8] : 0u;
        FUN_0204f044((void *)(unsigned long)owner, (u32)(s32)(s8)self[320], (void *)(unsigned long)p8);
        if (eff_id != 149) {
            u8 eff[100];
            s32 pos[3];
            FUN_0207a358(owner, *(s32 *)(self + 324), (s32)(s8)self[322]);
            FUN_0203ab7c(self);
            FUN_0203666c(eff);
            FUN_020345f0(pos, (s32 *)(self + 156));
            *(s32 *)(eff + 32) = pos[0];
            *(s32 *)(eff + 36) = pos[1];
            *(s32 *)(eff + 40) = pos[2];
            *(u16 *)(eff + 58) = *(u16 *)(self + 192);
            *(u32 *)(eff + 16) = p8;
            *(s32 *)(eff + 84) = eff_id;
            *(s32 *)(eff + 88) = owner;
            FUN_02046d94(eff, tech_lv, sub_id);
        }
        FUN_0204df5c(owner, *(s32 *)(self + 324), (s32)(s8)self[320], tech_lv);
    }
    self[320] = 0;
    *(s32 *)(self + 324) = -1;
    self[322] = 0;
}

/* 0x020703e0 -> 0x02070374: Technique charge-up aura VFX spawner */
void FUN_020703e0(u8 *self) {
    s32 owner;
    u8 eff[100];
    if (!self) return;
    owner = *(s32 *)(self + 252);
    if (FUN_02085880(owner) != 1) return;
    if (FUN_0203ae60(self) != 0) return;
    FUN_0203666c(eff);
    *(s32 *)(eff + 84) = 0;
    *(s32 *)(eff + 88) = owner;
    *(s32 *)(eff + 32) = 0;
    *(s32 *)(eff + 36) = 4096;
    *(s32 *)(eff + 40) = 0;
    *(u32 *)(eff + 28) |= (1u << 25) | (1u << 27);
    *(s32 *)(eff + 64) = 0;
    *(s32 *)(eff + 68) = 1;
    *(s32 *)(eff + 72) = 20;
    *(s32 *)(eff + 76) = -1;
    FUN_02046d94(eff, 0, 0);
}

/* 0x020707fc -> 0x020707b8: Deferred mid-mission weapon switch / equip model + VFX callback */
extern void  FUN_0203a6f8(void *, void *);
extern int   FUN_0203b6c4(void *);
extern void  FUN_0204f0c4(int, void *, int);

void FUN_020707fc(u8 *self) {
    if (!self) return;
    FUN_0203a6f8(self, self + 0x180);
    if (FUN_0203b6c4(self) == 0) {
        *(u32 *)(self + 0x240) = 24u;
    }
    if (FUN_02085880(*(s32 *)(self + 0xfc)) == 1) {
        FUN_0204f0c4(*(s32 *)(self + 0xfc), self + 0x180, 0);
    }
}

/* 0x0207096c -> 0x020708e8: Deferred Trap placement callback (Heal/Heat/Ice/Light Traps) */
extern void *FUN_0206f750(void *, const void *);
extern void  FUN_02031270(void *, int, int, void *);

void FUN_0207096c(u8 *self, u32 option) {
    u8 buf[100];
    s32 slot_copy[5];
    u8 *stage_mgr;
    if (!self) return;
    self[0x148] = (u8)option;
    FUN_0206f750(buf, self + 0x24);
    stage_mgr = (u8 *)DAT_02108c64;
    if (!stage_mgr) return;
    slot_copy[0] = *(s32 *)(stage_mgr + 0x24);
    slot_copy[1] = *(s32 *)(stage_mgr + 0x28);
    slot_copy[2] = *(s32 *)(stage_mgr + 0x2c);
    slot_copy[3] = *(s32 *)(stage_mgr + 0x30);
    slot_copy[4] = *(s32 *)(stage_mgr + 0x34);
    if (FUN_0206d36c(slot_copy, (void *)0) != 0) return;
    if ((s8)buf[0x20] != 2) return;
    if (DAT_02108c58) {
        s32 pos[3];
        pos[0] = *(s32 *)(self + 0x9c);
        pos[1] = *(s32 *)(self + 0xa0);
        pos[2] = *(s32 *)(self + 0xa4);
        FUN_02031270(DAT_02108c58, *(s32 *)(self + 0xfc), (s32)(s8)self[0x148], pos);
    }
}

/* 0x020b5564: Deferred Rifle PA #3 shockwave burst hitbox callback (scheduled by FUN_020b551c) */
extern void *FUN_02047ae8(void *);
extern void *FUN_0204fc0c(int, void *, void *, int);

void FUN_020b5564(s32 owner, s32 rate) {
    char *actor = (char *)FUN_0204daa8(owner);
    s32 pos[3];
    u32 desc[13];
    if (!actor) return;
    FUN_020345f0(pos, (s32 *)(actor + 0x9c));
    FUN_02047ae8(desc);
    desc[0] = (u32)owner;
    desc[3] = 7u;
    FUN_0204fc0c(rate, desc, pos, 1 << 14);
}

/* 0x020b55ec: Deferred Mechgun PA #2 16-shot bullet barrage callback (scheduled by FUN_020b559c) */
extern void  FUN_020b4b30(void *, void *);
extern u32   FUN_0204630c(int, void *);
extern int   FUN_02084684(int, void *, void *);
extern int   FUN_0204260c(void *, u32, void *, void *);
extern void  FUN_0204a8fc(void *, void *, void *, void *);
extern u16   FUN_0205c9e4(int, int);
extern void *FUN_02048d20(int, void *, u32, int, u32, u32, int, int);

void FUN_020b55ec(s32 owner, s32 hand) {
    u32 bone = (hand == 1) ? 5u : 8u;
    u8 item_rec[16];
    void *model = (void *)0;
    char *actor = (char *)FUN_0204daa8(owner);
    u32 kind, param;
    u8 key[4];
    u8 info[24];
    s32 dur = 0;
    int i;
    for (i = 0; i < 16; i++) item_rec[i] = 0;
    if (actor) {
        void *comp = *(void **)(actor + 0x1b0);
        if (comp) FUN_020b4b30(comp, item_rec);
        model = *(void **)(actor + 0x8c);
    }
    kind = (u32)item_rec[1];
    param = FUN_0204630c(owner, item_rec);
    key[0] = item_rec[0]; key[1] = item_rec[1]; key[2] = item_rec[2]; key[3] = item_rec[3];
    if (FUN_02084684(owner, key, info) != 0) {
        dur = (s32)((u32)info[8] << 9);
    }
    if (model) {
        s32 mat[12];
        s32 rot[9];
        s32 axis[3];
        s32 out[3];
        u32 angle;
        FUN_0204260c(model, bone, mat, rot);
        axis[0] = 4096; axis[1] = 0; axis[2] = 0;
        FUN_0204a8fc(out, mat, rot, axis);
        angle = (u32)FUN_0205c9e4(out[0] - mat[9], out[2] - mat[11]);
        FUN_02048d20((int)kind, out, angle, owner, param, 7u, dur, 1);
    }
}

/* Ghidra-missed Technique / Effect 3D VFX & SFX callbacks */
void FUN_02049b40(void *p) {
    if (p) FUN_02049b4c(p);
}

void FUN_0204da3c(u8 *p, u32 idx) {
    if (p && idx < 2u) *(u32 *)(p + idx * 4u + 8u) = 0u;
}

void FUN_0204f094(s32 slot, s32 kind) {
    u8 *actor = (u8 *)FUN_0208555c(slot);
    s32 pos[3];
    s32 bank = 3;
    if (!actor) return;
    FUN_020345f0(pos, (s32 *)(actor + 156));
    if (kind == 10) { kind = 0; bank = 72; }
    FUN_0204a8c4((void *)(unsigned long)bank, (void *)(unsigned long)kind, (u32)(unsigned long)pos, -1);
}

void FUN_0207bb18(u8 *self) {
    s32 n, i;
    if (!self) return;
    n = *(s32 *)(self + 324);
    for (i = 0; i < n; i++) {
        s32 t = *(s32 *)(self + 148);
        s32 lo = *(s32 *)(self + 344 + i * 4);
        s32 hi = *(s32 *)(self + 376 + i * 4);
        if (t >= lo && t <= hi) {
            FUN_0207bb60(self, (s32)(*(s16 *)(self + 328 + i * 2)), i);
        }
    }
}

void FUN_0207c4b4(void *p) {
    if (p) FUN_0207c4c0(p);
}

void FUN_0207d884(u8 *self) {
    u8 *owner;
    void *mdl;
    s32 mtx43[12], rot33[9], pos[3], tr[3];
    if (!self) return;
    owner = (u8 *)FUN_0204daa8(*(s32 *)(self + 232));
    if (!owner) return;
    mdl = *(void **)(owner + 140);
    if (!mdl) return;
    FUN_0204260c(mdl, 0u, mtx43, rot33);
    FUN_02035408(pos, (u32)mtx43[9], (u32)mtx43[10], (u32)mtx43[11]);
    *(s32 *)(self + 92)  = pos[0];
    *(s32 *)(self + 96)  = pos[1];
    *(s32 *)(self + 100) = pos[2];
    tr[0] = mtx43[9]; tr[1] = mtx43[10]; tr[2] = mtx43[11];
    FUN_020197fc(tr);
    FUN_02019784();
}

void FUN_0207dd40(u8 *p) {
    if (p && *(void **)(p + 48)) FUN_020487c8(*(void **)(p + 48), (u32)(*(u16 *)(p + 276)));
}

void FUN_0207e42c(u8 *p) {
    if (p && *(void **)(p + 48)) FUN_020487c8(*(void **)(p + 48), (u32)(*(u16 *)(p + 392)));
}

void FUN_020a7478(void) {
    void *p = *(void **)(DAT_0211a994 + 4);
    if (p) FUN_020a73a0(p, -1);
}

/* 0x020ac408: Local player melee attack hitbox/damage/hitspark/hitstop callback (2-arg for FUN_0203af64) */
extern int   FUN_02084684(int, void *, void *);
extern u32   FUN_0203a9d4(void *);
extern void *FUN_02084798(int, int);
extern void *FUN_020ac3b4(void *, int);
extern int   FUN_020525b8(void *, u32, void *);
extern int   FUN_0203aee0(void *);
extern int   FUN_0203c154(void *);
extern int   FUN_02086464(int, int);
extern int   FUN_020863d0(int);
extern void  FUN_0203c15c(void *, int, int);
extern void  FUN_0203c17c(void *);
extern void  FUN_020437d8(int, int, int, int, int *);
extern void  FUN_02086180(int, int, int, int);
extern void  FUN_0203c170(void *);
extern int   FUN_02078198(int);
extern int   FUN_0205256c(void *, int, void *);
extern void  FUN_02035408(void *, u32, u32, u32);
extern void *FUN_02046d94(void *, int, int);
extern int   FUN_0203bcac(void *, int);
extern int   DAT_020fc400;

void FUN_020ac408(u8 *self, u32 unused) {
    u32 hit[17];
    u32 effect[25];
    u8  item_b[16];
    u8  info[24];
    int xy[3];
    int damage;
    int limit, i, hitSomething;
    u8 *scanner;
    u8  index;
    (void)unused;

    if (!self) return;
    limit = 1;
    item_b[0] = 0xffu; item_b[1] = 0xffu; item_b[2] = 0xffu; item_b[3] = 0xffu;
    *(u32 *)(item_b + 4) = 0u;
    *(u32 *)(item_b + 8) = 0u;
    *(u32 *)(item_b + 12) = 0u;
    {
        u8 *sub = self + 0x20;
        int (**vt)(void *, void *) = *(int (***)(void *, void *))sub;
        if (vt && vt[2] && vt[2](sub, item_b) == 1) {
            u8 key[4];
            key[0] = item_b[0]; key[1] = item_b[1]; key[2] = item_b[2]; key[3] = item_b[3];
            if (FUN_02084684(*(int *)(self + 0xfc), key, info) == 1) {
                if (*(int *)(self + 0x240) == 12) {
                    u8 *pa = (u8 *)FUN_02084798((int)self[0x181], (int)FUN_0203a9d4(self));
                    limit = (int)info[9] + (int)(s8)pa[3];
                } else {
                    limit = (int)info[9];
                }
            }
        }
    }
    scanner = (u8 *)FUN_020ac3b4(self, (int)(s8)self[0x141]);
    if (!scanner || scanner[272] == 0u) return;
    if (limit > (int)scanner[272]) limit = (int)scanner[272];
    hitSomething = 0;
    for (index = 0; (int)index < limit; index++) {
        int owner, attack, part, target, state, oldBonus, bonus;
        if (FUN_020525b8(scanner, index, hit) != 1 || !(hit[13] & 1u)) continue;
        owner = *(int *)(self + 0xfc);
        attack = FUN_0203aee0(self);
        part = (int)hit[12];
        target = (int)hit[16];
        state = *(int *)(self + 0x240);
        oldBonus = FUN_0203c154(self);
        bonus = (!oldBonus && state == 12 && FUN_02086464(owner, target));
        if (bonus) {
            FUN_0203c15c(self, FUN_020863d0(target), DAT_020fc400);
        } else if (!oldBonus) {
            FUN_0203c17c(self);
        }
        damage = 0;
        FUN_020437d8(owner, attack, target, part, &damage);
        if (damage > 0) {
            if (state == 11) {
                FUN_02086180(owner, target, 1, part);
            } else if (bonus) {
                FUN_0203c170(self);
                FUN_02086180(owner, target, 2, part);
            }
        }
        if (!FUN_02078198(target)) {
            if (FUN_0205256c(scanner, 0, xy)) {
                for (i = 0; i < 25; i++) effect[i] = 0u;
                for (i = 0; i < 7; i++) ((u16 *)effect)[i] = 0xffffu;
                effect[4] = 0xffffffffu;
                effect[5] = 0xffffffffu;
                effect[6] = 4096u;
                effect[7] = 2u;
                effect[8] = (u32)xy[0];
                effect[9] = 4096u;
                effect[10] = (u32)xy[1];
                FUN_02035408(&effect[11], 4096u, 4096u, 4096u);
                effect[16] = 0xffffffffu;
                effect[17] = 1u;
                effect[18] = 16u;
                effect[19] = 0xffffffffu;
                effect[21] = 36u;
                effect[22] = (u32)owner;
                FUN_02046d94(effect, 0, 0);
            }
            hitSomething = 1;
        }
    }
    self[0x201] = (u8)((s8)self[0x201] + 1);
    if (hitSomething) {
        int stop = FUN_0203bcac(self, (int)item_b[1]);
        *(int *)(self + 0xe4) = -(int)(u16)stop;
    }
}

extern void *FUN_02085684(int);
extern int   FUN_0203b41c(void *);
extern int   FUN_02038774(void *);
extern int   FUN_02085880(int);
extern void  FUN_020345f0(s32 *, s32 *);
extern s32   FUN_0203bee0(void *);
extern s32   FUN_0205c86c(const s32 *);
extern void  FUN_02039108(void *, int, u32, int);
extern void  FUN_02037ff0(void *, const s32 *);
extern void  FUN_020750d0(void *, s32 *);
extern void  FUN_0206f7b8(void *);

void FUN_0207520c(u8 *self, u16 angle) {
    *(u16 *)(self + 600) = angle;
    FUN_02039108(self, 10, *(u32 *)(self + 216), 0);
}

/* Packet (2, 4): Player spawn / warp / position sync */
void FUN_0208c634(u8 *pkt) {
    s8 slot = (s8)pkt[15];
    u8 *pl = (u8 *)FUN_02085684((int)slot);
    if (!pl) return;
    int state = *(int *)(pl + 576);
    u8 flag = pkt[14];
    int skip = 0;
    if (FUN_0203b41c(pl) != 0 && flag != 6) {
        skip = 1;
    } else if (FUN_02038774(pl) != 0 && state != 7) {
        skip = 1;
    } else if (state == 12 || state == 15) {
        skip = 1;
    }
    if (skip) {
        if (flag == 1) FUN_0206f7b8(pl);
        return;
    }
    int is_local = FUN_02085880((int)slot);
    s32 cur_pos[3];
    FUN_020345f0(cur_pos, (s32 *)(pl + 180));
    s32 new_pos[3];
    new_pos[0] = *(s32 *)(pkt + 4);
    new_pos[1] = 0;
    new_pos[2] = *(s32 *)(pkt + 8);
    u16 angle = *(u16 *)(pkt + 12);
    int dead = FUN_0203ae60(pl);
    s32 speed = FUN_0203bee0(pl);
    s32 diff[3];
    diff[0] = new_pos[0] - cur_pos[0];
    diff[1] = new_pos[1] - cur_pos[1];
    diff[2] = new_pos[2] - cur_pos[2];
    int far = (FUN_0205c86c(diff) > (speed >> 3)) ? 1 : 0;
    int near_flag = far ? 0 : 1;
    int mode = 0;
    if (is_local != 0) {
        if (dead != 0) mode = 2;
        if (state == 7) mode = 1;
        else if (near_flag != 0) mode = 1;
    }
    if (mode == 1) {
        void (**vt)(void *, u32, u32) = *(void (***)(void *, u32, u32))pl;
        if (vt && vt[41]) vt[41](pl, (u32)angle, (u32)flag);
    } else if (mode == 2) {
        FUN_0207520c(pl, angle);
    }
    int do_snap = 1;
    if (is_local != 0) {
        u8 f2 = (u8)(flag - 1);
        int in_mask = (f2 <= 5u && ((43u & (1u << f2)) != 0)) ? 1 : 0;
        if (!in_mask) do_snap = 0;
    }
    int do_walk = (is_local != 0 && far != 0) ? 1 : 0;
    if (do_snap) {
        *(u16 *)(pl + 192) = angle;
        if (flag != 6) {
            void (**vt)(void *, u32) = *(void (***)(void *, u32))pl;
            if (vt && vt[40]) vt[40](pl, (u32)angle);
            FUN_02037ff0(pl, new_pos);
        }
    } else if (do_walk) {
        void (**vt)(void *, u32) = *(void (***)(void *, u32))pl;
        if (vt && vt[40]) vt[40](pl, (u32)angle);
        FUN_020750d0(pl, new_pos);
    }
    if (flag == 1) {
        pl[0x25a] = 1;
        FUN_0206f7b8(pl);
    } else if (flag == 3) {
        pl[0x25a] = 3;
    } else {
        pl[0x25a] = 0;
    }
    if (is_local != 0) {
        u32 *fl = (u32 *)(pl + 248);
        *fl = (*fl & ~3u) | (1u << 24);
    }
}

static void pkt_stub_log(u32 cat, u32 idx) {
    psz_host_log_hex((u32)(unsigned long)"[pkt] stub", cat, idx);
}

/* ---- Cat 6 Party Session / Roster / Mode-2 Handshake Packet Handlers ---- */
extern u8    DAT_0211a230[];
extern u8    DAT_0211a240[];
extern u8    DAT_0211a250[];
extern s32   FUN_02073198(void);
extern s32   FUN_02073218(int);
extern void  FUN_020b3bc0(void *);
extern void *FUN_0207355c(void *, void *);
extern void  FUN_020737c0(void);
extern s32   FUN_020c0da8(const void *, u64, const void *, const void *, s32 *);

/* 0x020732f8 ([pkt] 6, 0): Party start / ready state flag */
void FUN_020732f8(u8 *p) {
    s32 v = *(s32 *)(p + 4);
    if (v == 0 || v == 1 || v == 2) {
        DAT_0211a210[5] = (u8)v;
    }
}

/* 0x02073470 ([pkt] 6, 1): Peer friend-profile registration */
void FUN_02073470(u8 *p) {
    s8 mode = (s8)DAT_0211a210[4];
    if (mode == 2) {
        s32 slot = *(s32 *)(p + 4);
        if (slot == FUN_02073198()) return;
        s32 out_idx = -1;
        u64 val = (u64)(*(u32 *)(p + 8)) | ((u64)(*(u32 *)(p + 12)) << 32);
        FUN_020c0da8(p + 16, val, p + 28, p + 48, &out_idx);
        if (slot >= 0 && slot < 4) {
            *(s32 *)(DAT_0211a240 + slot * 4) = out_idx;
        }
    }
}

/* 0x020734fc ([pkt] 6, 2): Host receives peer 80B character info -> broadcasts full roster (6, 3) */
void FUN_020734fc(u8 *p) {
    int i;
    if ((s8)DAT_0211a230[12] != 1) return;
    for (i = 0; i < 4; i++) {
        if (!FUN_02073218(i)) {
            FUN_020b3bc0(DAT_0211a250 + i * 80);
        }
    }
    s32 slot = *(s32 *)(p + 4);
    if (slot == (s32)(s8)p[1] && slot >= 0 && slot < 4) {
        FUN_0207355c(DAT_0211a250 + slot * 80, p + 8);
        FUN_020737c0();
    }
}

/* 0x020739a4 ([pkt] 6, 4): Party difficulty / area unlock bitmask intersection */
void FUN_020739a4(u8 *p) {
    s32 slot = *(s32 *)(p + 4);
    if (slot != (s32)(s8)p[1] || slot < 0 || slot >= 4) return;
    DAT_0211a210[18] |= (u8)(1u << slot);
    *(u32 *)(DAT_0211a210 + 20) &= *(u32 *)(p + 8);
    *(u32 *)(DAT_0211a210 + 24) &= *(u32 *)(p + 12);
    FUN_0207355c(DAT_0211a250 + slot * 80, p + 16);
}

/* 0x02073a94 ([pkt] 6, 5): Party difficulty / mode / quest header sync */
void FUN_02073a94(u8 *p) {
    DAT_0211a210[16] = (u8)(*(s32 *)(p + 4));
    DAT_0211a210[17] = (u8)(*(s32 *)(p + 8));
    *(u16 *)(DAT_0211a210 + 28) = *(u16 *)(p + 16);
}

void FUN_02073af0(void *p) { (void)p; pkt_stub_log(6, 6); }
void FUN_02073b10(void *p) { (void)p; pkt_stub_log(6, 7); }
/* ---- Cat 5 Room Object / Key Card / Door Packet Handlers ---- */
extern void *DAT_02108c54;
extern u8   *FUN_02030a98(void *, void *);
extern void  FUN_0209cfd8(void *, int, int);
extern void  FUN_0208ebb4(void *);
extern void  FUN_0208ec18(void *);

/* 0x02076b40 ([pkt] 5, 1): Floor switch / gate activation */
void FUN_02076b40(u8 *p) {
    if ((s8)p[8] == 0) {
        u8 *flag = FUN_02030a98(DAT_02108c54, p + 4);
        *flag |= 1u;
    }
}

/* 0x0208c308 ([pkt] 5, 4): Key card pickup */
void FUN_0208c308(u8 *p) {
    if ((s8)p[8] == 0) {
        u8 *flag = FUN_02030a98(DAT_02108c54, p + 4);
        *flag |= 1u;
        FUN_0209cfd8((u8 *)FUN_02031a74() + 0x2c, (int)(s8)p[6], (int)(s8)p[9]);
    }
}

/* 0x0208eb98 ([pkt] 5, 5): Key card door unlock */
void FUN_0208eb98(u8 *p) {
    s8 kind = (s8)p[8];
    if (kind == 0) {
        FUN_0208ebb4(p);
    } else if (kind == 1) {
        FUN_0208ec18(p);
    }
}
/* ---- Cat 7 Quest Packet Handlers + ARM9 Quest/Stage Helpers ---- */
extern u8    g_arm9_mem[];
extern void *DAT_02108c68;
extern u8    DAT_0211a3c4[];
extern void  FUN_02078ae0(int);
extern void  FUN_02078c80(int);
extern void  FUN_02031e4c(void *);
extern void  FUN_02096984(void *);
extern void  FUN_020333b4(void *, int);
extern void  FUN_020853a8(void);
extern void  FUN_0207f40c(void *, int, int, int);
extern void  FUN_020324b0(void *);
extern void  FUN_020b4700(void);
extern void  FUN_02093e60(void *);
extern void *FUN_0208724c(void *);
extern void  FUN_020a151c(void *, int);
extern void  FUN_020a14c4(void *, int, int);
extern void  FUN_020a1234(int, int);
extern void  FUN_020a14a0(void *, int);
extern int   FUN_020967cc(void *, int);
extern void  FUN_020a1444(void *, int);
extern void *FUN_02032208(void *, int, int, int, int);
extern void *FUN_02032250(void *, int);

void FUN_02065630(const void *src, void *dst) {
    const u32 *s = (const u32 *)src;
    u32 *d = (u32 *)dst;
    int i;
    for (i = 0; i < 8; i++) d[i] = s[i];
}

void *FUN_02032134(void *self) {
    u8 *q = (u8 *)FUN_02031c88(self);
    if (!q) return (void *)0;
    return FUN_02032208(self, *(s32 *)(q + 0), (int)(s8)DAT_0211a3c4[12], 0, (int)(s8)q[0x38]);
}

void *FUN_02032164(void *self) {
    u8 *q = (u8 *)FUN_02031c88(self);
    if (!q) return (void *)0;
    return FUN_02032208(self, *(s32 *)(q + 0), (int)(s8)DAT_0211a3c4[12], 1, (int)(s8)q[0x39]);
}

void *FUN_02032194(void *self) {
    u8 *q = (u8 *)FUN_02031c88(self);
    if (!q) return (void *)0;
    s32 v = *(s32 *)(q + 12);
    if (v <= 0 || v >= 8) return (void *)0;
    return FUN_02032250(self, v - 1);
}

void *FUN_02077e08(u8 *self) {
    return self ? *(void **)(self + 0x11c) : (void *)0;
}

void FUN_02078d1c(int player_idx, int flag_bit) {
    if (flag_bit >= 0 && flag_bit < 6 && player_idx >= 0 && player_idx < 4) {
        DAT_0211a3d4[player_idx] |= (1u << flag_bit);
    }
}

void FUN_02078638(int player_idx) {
    if (player_idx >= 0 && player_idx < 4) {
        DAT_0211a3d4[player_idx] &= ~2u;
    }
}

int FUN_02078654(int quest_id) {
    int i;
    if (quest_id != *(s32 *)(DAT_0211a3b8 + 20)) return 0;
    FUN_02078ae0(1);
    FUN_02078c80(1);
    for (i = 0; i < 4; i++) {
        DAT_0211a3d4[i] &= ~16u;
        DAT_0211a3d4[i] &= ~32u;
    }
    {
        u8 *slot = (u8 *)FUN_020870c4(FUN_02086e3c());
        if (slot) *(u32 *)(slot + 0xd3c) = 0u;
    }
    return 1;
}

void FUN_02093d9c(u8 *stage_mgr, int flag) {
    u8 tmp[16];
    *(u32 *)(stage_mgr + 32) = 1u;
    FUN_0207f40c(tmp, 0, 0, 1);
    FUN_02093d24(stage_mgr, tmp, flag);
}

void FUN_02033118(u8 *stage_mgr, int flag) {
    if (flag == 0) {
        *(u16 *)(stage_mgr + 4) &= (u16)~0x80u;
        FUN_020324b0(stage_mgr + 108);
    }
}

void FUN_0204f3b0(void) {
    FUN_020b4700();
}

void FUN_020a0f9c(int quest_id, int mode, int difficulty, int kind) {
    u8 *save = (u8 *)FUN_0208724c(FUN_02086e3c());
    if (mode == 0) {
        FUN_020a151c(save + 0x644 + 404, kind);
    } else if (mode == 2) {
        FUN_020a14c4(save + 0x644 + 404, quest_id, difficulty);
        if (kind == 8 && DAT_02108c64) {
            FUN_020a1234((int)(s8)((u8 *)DAT_02108c64)[21], difficulty);
        }
    } else {
        FUN_020a14a0(save + 0x644 + 404, quest_id);
        {
            const s8 *tbl = (const s8 *)(g_arm9_mem + 0xf4c2au);
            int i;
            for (i = 0; i < 5; i++) {
                if (FUN_020967cc(FUN_02096488(), (int)tbl[i * 2])) {
                    u8 *sv = (u8 *)FUN_0208724c(FUN_02086e3c());
                    FUN_020a1444(sv + 0x644 + 236, (int)tbl[i * 2 + 1]);
                }
            }
        }
    }
}

void FUN_0209cd60(u8 *p) { FUN_02078638((int)(s8)p[1]); }
void FUN_0209cd6c(u8 *p) {
    if (!FUN_02078654(*(s32 *)(p + 4))) return;
    FUN_02031e4c(FUN_02031a74());
    {
        u8 *st = (u8 *)DAT_02108c64;
        int in_field = 0;
        if (st && ((s8)st[20] == 1 || (s8)st[16] == 1)) in_field = 1;
        if (in_field && st) FUN_02093d9c(st, 1);
        FUN_02096984(FUN_02096488());
        if (DAT_02108c68) FUN_020333b4(DAT_02108c68, in_field);
        if (st) FUN_02033118(st, in_field);
        FUN_0204f3b0();
        FUN_020853a8();
    }
}
void FUN_0209cde8(u8 *p) {
    if (!FUN_02078408(*(s32 *)(p + 4), 1)) return;
    {
        u8 *q = (u8 *)FUN_02031c88(FUN_02031a74());
        if (q) {
            FUN_020a0f9c(*(s32 *)(DAT_0211a3c4 + 8), (int)(s8)DAT_0211a3c4[12],
                         (int)(s8)DAT_0211a3c4[13], *(s32 *)(q + 12));
        }
        FUN_0204f3b0();
        FUN_020853a8();
    }
}
void FUN_0209ce24(u8 *p) { FUN_02078d1c((int)(s8)p[1], 4); }
void FUN_0209ce34(u8 *p) { FUN_02078d1c((int)(s8)p[1], 5); }
void FUN_0209ce44(u8 *p) { (void)p; if (DAT_02108c64) FUN_02093e60(DAT_02108c64); }

/* 0x020941b0: Return total area count in quest (102 for Eternal Tower, else p[2]) */
int FUN_020941b0(const s32 *p) {
    if (!p) return 0;
    if (p[0] == 8) return 102;
    return p[2];
}

/* 0x02070760 -> 0x020706e8: Delayed effect callback (2-arg for FUN_020500b0) */
extern void FUN_0203666c(void *);
extern void FUN_0203647c(void *, const void *, const void *);

void FUN_02070760(u8 *actor, u32 unused) {
    u32 effect[25];
    s32 base_pos[3];
    s32 ofs[3];
    s32 out_pos[3];
    (void)unused;
    if (!actor) return;
    if (FUN_02085880(*(int *)(actor + 252)) != 1) return;
    FUN_0203666c(effect);
    effect[21] = 0u;
    effect[22] = *(u32 *)(actor + 252);
    FUN_020345f0(base_pos, (s32 *)(actor + 156));
    ofs[0] = 0;
    ofs[1] = 4096;
    ofs[2] = 0;
    FUN_0203647c(out_pos, base_pos, ofs);
    effect[8] = (u32)out_pos[0];
    effect[9] = (u32)out_pos[1];
    effect[10] = (u32)out_pos[2];
    effect[17] = 1u;
    effect[18] = 20u;
    effect[19] = 0xffffffffu;
    effect[7] |= (2u << 26);
    FUN_02046d94(effect, 0, 0);
}
/* ---- Live Multiplayer Sync Packet Handlers (Cat 2, 3, 8, 10) ---- */
extern void  FUN_02037ff0(void *, const s32 *);
extern void  FUN_0203bca0(void *);
extern void  FUN_0206ffbc(void *);
extern void  FUN_0206f1e0(void *, u32);
extern void  FUN_0206f150(void *, u32, u32);
extern void  FUN_0206f250(void *, u32, s32, s32, u32, s32);
extern void  FUN_0203bad8(void *, void *, u32, u32);
extern void  FUN_0203bbdc(void *, s32, s32);
extern void  FUN_02070980(void *, s32, u32);
extern void *FUN_02085640(void);
extern int   FUN_020855bc(int);
extern void  FUN_0204c69c(void *, s32);
extern u8   *FUN_020a0ce8(void);
extern s32   FUN_02084c70(void *);
extern void *FUN_020c1138(s32);
extern void  FUN_020a15a4(void *, u32, u32, s32);
extern u8    DAT_0211a51c[];

/* 0x02073b30: Map Mode 2 peer slot -> friend-list record index */
s32 FUN_02073b30(s32 slot) {
    if (FUN_02073218(slot) != 1) return -1;
    if ((s8)DAT_0211a210[4] == 2 && slot >= 0 && slot < 4) {
        return *(s32 *)(DAT_0211a240 + slot * 4);
    }
    return -1;
}

/* 0x0208c398 ([pkt] 2, 1): Remote player movement & position sync */
void FUN_0208c398(u8 *p) {
    s32 slot = (s32)(s8)p[12];
    u8 *actor = (u8 *)FUN_02085684(slot);
    if (!actor || FUN_0203b41c(actor) != 0) return;
    if (FUN_02085880(slot) == 1) {
        if ((*(u32 *)(actor + 248) & (1u << 24)) == 0) {
            s32 pos[3] = { *(s32 *)(p + 4), 0, *(s32 *)(p + 8) };
            FUN_02037ff0(actor, pos);
            *(u16 *)(actor + 192) = *(u16 *)(p + 14);
            *(u32 *)(actor + 248) &= ~3u;
            *(u32 *)(actor + 248) |= (1u << 24);
        }
        {
            s32 pos[3] = { *(s32 *)(p + 4), 0, *(s32 *)(p + 8) };
            FUN_020750d0(actor, pos);
        }
    } else {
        s32 pos[3] = { *(s32 *)(p + 4), 0, *(s32 *)(p + 8) };
        FUN_02037ff0(actor, pos);
        *(u16 *)(actor + 192) = *(u16 *)(p + 14);
        *(u32 *)(actor + 248) &= ~(1u << 24);
        if (p[13] == 1) {
            *(u16 *)(actor + 340) = 10000u;
        } else {
            FUN_0203bca0(actor);
        }
    }
    if (*(s32 *)(actor + 576) == 19) {
        FUN_0206ffbc(actor);
    }
}

/* 0x0208c4a0 ([pkt] 2, 2): Remote player facing / turn sync */
void FUN_0208c4a0(u8 *p) {
    s32 slot = (s32)(*(s16 *)(p + 6));
    u8 *actor = (u8 *)FUN_0208555c(slot);
    if (!actor || FUN_0203b41c(actor) != 0) return;
    if (FUN_02085880(slot) == 1) {
        if ((*(u32 *)(actor + 248) & (1u << 24)) == 0) {
            *(u32 *)(actor + 248) &= ~3u;
            *(u32 *)(actor + 248) |= (1u << 24);
        }
        {
            int (**vt)(void *) = *(int (***)(void *))actor;
            if (vt && vt[16] && vt[16](actor) == 2) {
                FUN_0206f1e0(actor, *(u16 *)(p + 4));
            }
        }
    } else {
        *(u32 *)(actor + 248) &= ~(1u << 24);
    }
}

/* 0x0208c544 ([pkt] 2, 3): Remote player dodge / roll / action sync */
void FUN_0208c544(u8 *p) {
    s32 slot = *(s32 *)(p + 20);
    u8 *actor = (u8 *)FUN_02085684(slot);
    if (!actor || FUN_0203b41c(actor) != 0) return;
    if (FUN_02085880(slot) == 1) {
        if ((*(u32 *)(actor + 248) & (1u << 24)) == 0) {
            s32 pos[3] = { *(s32 *)(p + 4), 0, *(s32 *)(p + 8) };
            FUN_02037ff0(actor, pos);
            *(u16 *)(actor + 192) = *(u16 *)(p + 12);
            *(u32 *)(actor + 248) &= ~3u;
            *(u32 *)(actor + 248) |= (1u << 24);
        }
        *(u16 *)(actor + 192) = *(u16 *)(p + 12);
        *(u16 *)(actor + 194) = *(u16 *)(p + 14);
        FUN_0206f150(actor, *(u16 *)(p + 16), *(u32 *)(actor + 268));
    } else {
        s32 pos[3] = { *(s32 *)(p + 4), 0, *(s32 *)(p + 8) };
        FUN_02037ff0(actor, pos);
        *(u16 *)(actor + 192) = *(u16 *)(p + 12);
        *(u32 *)(actor + 248) &= ~(1u << 24);
    }
    if (*(s32 *)(actor + 576) == 19) {
        FUN_0206ffbc(actor);
    }
}

/* 0x0208c814 ([pkt] 2, 5): Remote player melee / PA / combo attack dispatch */
void FUN_0208c814(u8 *p) {
    s32 slot = *(s32 *)(p + 8);
    u8 *actor = (u8 *)FUN_02085684(slot);
    if (!actor || FUN_0203b41c(actor) != 0) return;
    if (FUN_02085880(slot) != 1) return;
    *(u32 *)(actor + 248) &= ~128u;
    {
        typedef void (*AtkFn)(void *, u32, s32);
        AtkFn *vt = *(AtkFn **)actor;
        s32 kind = (s32)(s8)p[6];
        u32 a1 = *(u16 *)(p + 4);
        s32 a2 = (s32)(s8)p[7];
        switch (kind) {
            case 1: vt[17](actor, a1, a2); break;
            case 2: vt[18](actor, a1, a2); break;
            case 3: vt[19](actor, a1, a2); break;
            case 4: *(u32 *)(actor + 248) |= 128u; vt[17](actor, a1, a2); break;
            case 5: *(u32 *)(actor + 248) |= 128u; vt[18](actor, a1, a2); break;
            case 6: *(u32 *)(actor + 248) |= 128u; vt[19](actor, a1, a2); break;
            case 7: vt[20](actor, a1, a2); break;
            case 8: vt[21](actor, a1, a2); break;
            case 9: vt[22](actor, a1, a2); break;
            default: break;
        }
    }
}

/* 0x0208c918 ([pkt] 2, 6): Remote player technique / projectile / item cast */
void FUN_0208c918(u8 *p) {
    s32 slot = *(s32 *)(p + 8);
    u8 *actor = (u8 *)FUN_0208555c(slot);
    if (!actor || FUN_0203b41c(actor) != 0 || FUN_0203ae60(actor) != 0) return;
    if (FUN_02085880(slot) != 1) return;
    {
        int (**vt)(void *) = *(int (***)(void *))actor;
        if (vt && vt[16] && vt[16](actor) == 1) return;
    }
    FUN_0206f250(actor, *(u16 *)(p + 4), (s32)(s8)p[6], (s32)(s8)p[7],
                 *(u32 *)(p + 12), (s32)(*(s16 *)(p + 16)));
}

void FUN_0208c978(void *p) { (void)p; pkt_stub_log(2, 7); }

/* 0x0208ccdc ([pkt] 2, 10): Remote player stance / emote animation */
void FUN_0208ccdc(u8 *p) {
    s32 slot = *(s32 *)(p + 4);
    u8 *actor = (u8 *)FUN_0208555c(slot);
    if (!actor || FUN_02085880(slot) == 0) return;
    {
        typedef void (*StanceFn)(void *, s32);
        StanceFn *vt = *(StanceFn **)actor;
        if (vt && vt[26]) vt[26](actor, (s32)(s8)p[8]);
    }
}

void FUN_0208cf48(void *p) { (void)p; pkt_stub_log(2, 16); }

/* 0x0208d000 ([pkt] 2, 17): Party buff / debuff status sync */
void FUN_0208d000(u8 *p) {
    int i;
    for (i = 0; i < 4; i++) {
        void *actor = FUN_0208555c((s32)(s8)p[4 + i]);
        if (actor) {
            FUN_0203bad8(actor, p + 8, *(u32 *)(p + 12), *(u32 *)(p + 16));
        }
    }
}

/* 0x0208d21c ([pkt] 2, 22): Party stat / heal notification for local player */
void FUN_0208d21c(u8 *p) {
    u8 *local = (u8 *)FUN_02085640();
    int i;
    if (!local) return;
    for (i = 0; i < 4; i++) {
        if ((s32)(s8)p[4 + i] == *(s32 *)(local + 252)) {
            FUN_0203bbdc(local, (s32)(*(s16 *)(p + 8)), (s32)(*(s16 *)(p + 10)));
        }
    }
}

/* 0x0208d250 ([pkt] 2, 23): Remote player status effect / VFX */
void FUN_0208d250(u8 *p) {
    u8 *actor = (u8 *)FUN_0208555c((s32)(s8)p[4]);
    if (!actor) return;
    {
        int (**vt)(void *) = *(int (***)(void *))actor;
        if (vt && vt[16] && vt[16](actor) == 1) return;
    }
    FUN_02070980(actor, (s32)(s8)p[5], *(u16 *)(p + 6));
}

/* 0x02085fc8 ([pkt] 8, 1): Peer left party -> remove actor & slot */
void FUN_02085fc8(u8 *p) {
    if (DAT_0211a52c) {
        FUN_02084e9c((void *)(unsigned long)(*(u32 *)(p + 4)));
    }
}

void FUN_020861dc(void *p) { (void)p; pkt_stub_log(8, 3); }

/* 0x0204f4e8 ([pkt] 3, 1): Enemy state sync */
void FUN_0204f4e8(u8 *p) {
    s32 target = (s32)(s8)p[4];
    s32 local_id = (s32)(unsigned long)FUN_020854f8(FUN_02073198());
    if (target == local_id && local_id != (s32)(s8)p[1]) return;
    if (FUN_02085880(target) == 0) return;
    if (FUN_02078188() == 0) return;
    if (FUN_020855bc(target) == 1) return;
    {
        u8 *actor = (u8 *)FUN_0208555c(target);
        if (!actor) return;
        u8 *sub = *(u8 **)(actor + 436);
        if (!sub) return;
        void *ctrl = *(void **)(sub + 20);
        if (!ctrl) return;
        FUN_0204c69c(ctrl, (s32)(s8)p[5]);
    }
}

/* 0x0204f8e8 ([pkt] 3, 7): HP/PP heal (Monomate/Fluid/Resta), trap hit, and revive (Moon Atomizer) */
extern void FUN_0208d7e4(void *, int, int, int, unsigned short);
extern int  FUN_020855bc(int);
extern void FUN_0203d200(void *, int);
extern void FUN_02095508(void *, int);

void FUN_0204f8e8(u8 *p) {
    int target_id = (int)(s8)p[4];
    int mode = (int)(s8)p[5];
    if (mode == 0) {
        int hp = (int)(s16)*(s16 *)(p + 8);
        int pp = (int)(s16)*(s16 *)(p + 10);
        u8 *actor = (u8 *)FUN_0208555c(target_id);
        int (**vt)(void *);
        int kind;
        u16 max_hp, max_pp, cur_hp, cur_pp;
        if (!actor || FUN_0203ae60(actor)) return;
        vt = *(int (***)(void *))actor;
        if (!vt || !vt[16]) return;
        kind = vt[16](actor);
        if (kind != 1 && kind != 3) return;
        max_hp = *(u16 *)(actor + 92);
        max_pp = *(u16 *)(actor + 94);
        cur_hp = *(u16 *)(actor + 0x14e);
        cur_pp = *(u16 *)(actor + 0x150);
        if ((hp > 0 && cur_hp < max_hp) || (pp > 0 && cur_pp < max_pp)) {
            FUN_0208d7e4(actor + 588, target_id, hp, pp, 3u);
        }
    } else if (mode == 1) {
        int atk = (int)(s8)p[6];
        FUN_020437d8(target_id, atk, target_id, atk, (int *)0);
    } else if (mode == 2) {
        int kind = (int)(s8)p[6];
        int slot_type = FUN_020855bc(target_id);
        if (slot_type == 1) {
            if (DAT_02108d04) FUN_0203d200(DAT_02108d04, kind);
        } else if (slot_type == 3) {
            void *actor = FUN_0208555c(target_id);
            if (actor) FUN_02095508(actor, kind);
        }
    }
}
void FUN_020a98a4(void *p) { (void)p; pkt_stub_log(9, 1); }

/* 0x020b2ffc ([pkt] 10, 0): Peer player visual/records sync */
void FUN_020b2ffc(u8 *p) {
    s32 from_slot = (s32)(s8)p[1];
    u8 *rec_mgr = FUN_020a0ce8();
    if (from_slot == FUN_02084c70(DAT_0211a51c)) return;
    {
        u8 *friend_rec = (u8 *)FUN_020c1138(FUN_02073b30(from_slot));
        int i;
        if (!friend_rec) return;
        for (i = 0; i < 12; i++) {
            FUN_020a15a4(rec_mgr + 604, *(u32 *)(p + 4 + i * 4), *(u16 *)(friend_rec + 6), i);
        }
    }
}

/* ============================================================================
 * Remaining ARM9 indirect/spatial-collision/canvas/launcher functions
 * (semantics from drafts/near/arm9/ + ROM disassembly)
 * ============================================================================ */
extern void *FUN_020bc890(void *);
extern u8   *FUN_020bc7dc(void *);

int FUN_020351f4(void *grid, int *hit, u8 *ctx) {
    if (!grid) return 1;
    void *sub = FUN_020bc890(grid);
    if (!sub) return 1;
    u8 *tbl = FUN_020bc7dc(sub);
    if (!tbl) return 1;
    u16 attr = *(u16 *)(tbl + ((*hit) << 3) + 6);
    u16 want = *(u16 *)(ctx + 4);
    if (want & attr) {
        *(u32 *)(ctx + 0) = (u32)attr;
        *(u32 *)(ctx + 8) = 1u;
        return 0;
    }
    return 1;
}

typedef struct { u16 type, index; } QState_020bcbc0;
typedef struct { u8 types[4]; u16 indices[4]; int x0, z0, x1, z1; } QNode_020bcbc0;
typedef struct { int unused[2]; QNode_020bcbc0 *nodes; QState_020bcbc0 *leaves; } QTree_020bcbc0;
typedef struct { int unused; QTree_020bcbc0 *tree; } QCtx_020bcbc0;
typedef int (*QCb_020bcbc0)(void *, int *, void *);
extern int  FUN_020bcb60(QCtx_020bcbc0 *, int, int, void *, void *, QCb_020bcbc0, void *);
extern int  FUN_020bcd54(int *, int *, int *, int *, void *);
extern void FUN_020bcda0(QState_020bcbc0 *, QState_020bcbc0 *);

int FUN_020bcbc0(QCtx_020bcbc0 *self, void *model, void *point, QCb_020bcbc0 callback, void *arg) {
    QState_020bcbc0 stack[65], current;
    int count = 0, found, x0, z0, x1, z1, xmid, zmid;
    QNode_020bcbc0 *node;
    QState_020bcbc0 *leaf;
    stack[0].type = 0;
    stack[0].index = 0;
    current.type = (self->tree && self->tree->nodes != 0) ? 1 : 0;
    current.index = 0;
    while (count >= 0) {
        if (!current.type) {
            leaf = &self->tree->leaves[current.index];
            if (!FUN_020bcb60(self, leaf->type, leaf->index, point, model, callback, arg)) return 1;
            FUN_020bcda0(&current, &stack[count]);
            count--;
        } else {
            node = &self->tree->nodes[current.index];
            found = 0;
            x0 = node->x0; z0 = node->z0; x1 = node->x1; z1 = node->z1;
            zmid = (z0 + z1) >> 1;
            xmid = (x0 + x1) >> 1;
            if (FUN_020bcd54(&x0, &z0, &xmid, &zmid, point)) {
                current.type = node->types[0]; current.index = node->indices[0];
                found++;
            }
            if (FUN_020bcd54(&xmid, &z0, &x1, &zmid, point)) {
                if (found) {
                    count++; if (count >= 65) return 0;
                    stack[count].type = node->types[1]; stack[count].index = node->indices[1];
                } else {
                    current.type = node->types[1]; current.index = node->indices[1];
                }
                found++;
            }
            if (FUN_020bcd54(&x0, &zmid, &xmid, &z1, point)) {
                if (found) {
                    count++; if (count >= 65) return 0;
                    stack[count].type = node->types[2]; stack[count].index = node->indices[2];
                } else {
                    current.type = node->types[2]; current.index = node->indices[2];
                }
                found++;
            }
            if (FUN_020bcd54(&xmid, &zmid, &x1, &z1, point)) {
                if (found) {
                    count++; if (count >= 65) return 0;
                    stack[count].type = node->types[3]; stack[count].index = node->indices[3];
                } else {
                    current.type = node->types[3]; current.index = node->indices[3];
                }
                found++;
            }
            if (!found) {
                FUN_020bcda0(&current, &stack[count]);
                count--;
            }
        }
    }
    return 1;
}

struct Canvas179d4 { u8 *pixels; u32 width, height; u8 depth; u8 pad[3]; u32 layout; };
extern u32  FUN_02016f34(u32, u32, u32, u32, u32, u32);
extern void FUN_02017048(void *, int, int, int, int, u32, u32);

void FUN_020179d4(struct Canvas179d4 *canvas, u32 color, int x, int y, int width, int height) {
    u32 depth = canvas->depth, pattern, bytes = depth * 8, canvasWidth, canvasHeight, layout;
    u8 *pixels;
    int right = (int)((u32)x + (u32)width), bottom = (int)((u32)y + (u32)height);
    int startX = (int)((u32)x & ~7u), startY = (int)((u32)y & ~7u);
    int endX = (int)(((u32)right + 7u) & ~7u), endY = (int)(((u32)bottom + 7u) & ~7u);
    int row, column, tileX, tileY, localY, spanY, localX, spanX;
    if (depth == 4) { pattern = color | (color << 4); pattern |= pattern << 8; }
    else pattern = color | (color << 8);
    pattern |= pattern << 16;
    layout = canvas->layout; canvasWidth = canvas->width; canvasHeight = canvas->height; pixels = canvas->pixels;
    for (row = startY, tileY = startY / 8; row < endY; row = (int)((u32)row + 8), tileY++) {
        localY = row >= y ? 0 : (int)((u32)y - (u32)row);
        spanY = (int)((u32)bottom - (u32)row); if (spanY > 8) spanY = 8; spanY -= localY;
        for (column = startX, tileX = startX / 8; column < endX; column = (int)((u32)column + 8), tileX++) {
            u32 index = FUN_02016f34((u32)tileX, (u32)tileY, canvasWidth, canvasHeight, layout & 255u, (layout >> 8) & 255u);
            localX = column < x ? (int)((u32)x - (u32)column) : 0;
            spanX = (int)((u32)right - (u32)column); if (spanX > 8) spanX = 8; spanX -= localX;
            FUN_02017048(pixels + index * bytes, localX, localY, spanX, spanY, pattern, depth);
        }
    }
}

void FUN_02092f6c(void *s) { (void)s; }

/* ============================================================================
 * Stage Special Object / City NPC Resource Loader (FUN_020506dc) + Stage helpers
 * ============================================================================ */
extern int   FUN_020507f4(void *, const int *);
extern int   FUN_020038ec(void *, u32, const char *, ...);
extern void  FUN_02050148(void *, void *, int);
extern void  FUN_020456bc(void *, int);
extern void  FUN_0200c938(void *, u32);
extern void  FUN_02098464(void *);
extern void  FUN_02097c78(void *, void *);
extern void *FUN_020856bc(u32);
extern void  FUN_020959f8(void *, int);
extern void *memset(void *dst, int c, unsigned long n);

extern const char *DAT_020ed6e8[];
extern const char  DAT_020f93b0[];
extern s32   DAT_020fab30[];
extern void *DAT_0211a5d4;
extern void *DAT_0211a61c;

extern void  FUN_02050948(void *, void *, s32, s32);
extern void *FUN_020508ec(void *, void *);
extern void *FUN_02033d60(void *, u32, s32, u32);
extern void  FUN_02033dec(void *, void *, u32);

/* Octo Diablo boss skybox/background spawner (o0s_zsky from special_02z, type 18) */
void FUN_02095e70(void **self) {
    void *mgr = DAT_02108c84;
    void *obj_mgr = DAT_0210e240;
    u16 *rec = (u16 *)0;
    if (obj_mgr) {
        u8 key[4];
        FUN_02050948(key, obj_mgr, 18, 0);
        rec = (u16 *)FUN_020508ec(obj_mgr, key);
    }
    if (mgr && rec && rec[0] != 0xffffu) {
        void *node = FUN_02033d60(mgr, (u32)rec[0], 1, 0xffffu);
        *self = node;
        if (node) {
            FUN_02033dec(mgr, node, (u32)rec[4]);
        }
    }
}

void FUN_02095e20(void) {
    void **p = (void **)FUN_020ba894(4);
    if (p) {
        p[0] = (void *)0;
        DAT_0211a5d4 = p;
        FUN_02095e70(p);
    }
    DAT_0211a5d4 = p;
}

void FUN_020506dc(void *self_p, void *stage_info) {
    u8 *self = (u8 *)self_p;
    int idx = FUN_020507f4(self, (const int *)stage_info);
    if (idx != -1 && idx >= 0 && idx < 13) {
        char path[64];
        FUN_020038ec(path, 64u, DAT_020f93b0, DAT_020ed6e8[idx]);
        FUN_02050148(self + 24, path, 1);
        if (idx == 7) FUN_02095e20();
    }
    {
        int i, j;
        for (i = 0; i < 4; i++) {
            u8 *row = self + i * 14;
            u16 tmp[7];
            for (j = 0; j < 2; j++) *(u16 *)(row + 88 + j * 2) = 0xffffu;
            for (j = 0; j < 2; j++) *(u16 *)(row + 92 + j * 2) = 0xffffu;
            for (j = 0; j < 3; j++) *(u16 *)(row + 96 + j * 2) = 0xffffu;
            for (j = 0; j < 7; j++) tmp[j] = 0xffffu;
            FUN_020456bc(tmp, 66 + i);
            *(u16 *)(row + 88) = tmp[0];
            *(u16 *)(row + 92) = tmp[1];
            *(u16 *)(row + 96) = tmp[2];
        }
    }
}

void FUN_0208edf4(void) {
    DAT_020fab30[0] = -1;
    DAT_020fab30[1] = 0;
}

void FUN_0209c4f8(void *self_p) {
    u8 *self = (u8 *)self_p;
    int i;
    for (i = 0; i < 4; i++) {
        u8 *obj = *(u8 **)(self + i * 4);
        if (obj && *(u32 *)(obj + 8) == 0u) {
            void (**vt)(void *) = *(void (***)(void *))obj;
            if (vt && vt[0]) vt[0](obj);
        }
    }
}

void FUN_0209c5a4(u8 *self, int idx) {
    if (idx >= 0 && idx < 4) {
        memset(self + 8 + idx * 28, 0, 28);
    }
}

void FUN_0209a8cc(void) {
    if (!DAT_0211a61c) {
        u8 *p = (u8 *)FUN_020ba894(176);
        if (p) {
            int i;
            *(u32 *)(p + 0) = 0;
            p[4] = 225;
            *(u32 *)(p + 12) = 0;
            FUN_0200c938(p + 16, 8u);
            *(u32 *)(p + 24) = 0;
            for (i = 0; i < 16; i++) {
                u8 *e = p + 28 + i * 8;
                *(u16 *)(e + 0) = 0xffffu;
                e[2] = 0;
                e[3] = 0;
            }
            *(u32 *)(p + 156) = 0;
            *(u32 *)(p + 160) = 0;
            *(u32 *)(p + 164) = 0;
            *(u32 *)(p + 168) = 0;
            *(u32 *)(p + 172) = 0;
            *(u32 *)(p + 0) = 1;
            *(u32 *)(p + 16) = 0;
            *(u32 *)(p + 20) = 0;
            *(u32 *)(p + 8) = 10;
        }
        DAT_0211a61c = p;
    }
}

void FUN_02096a24(u8 *self) {
    u8 *sub = *(u8 **)(self + 32);
    if (!sub) return;
    FUN_02098464(sub);
    int i, count = *(int *)(self + 4);
    for (i = 0; i < count; i++) {
        u8 *ent = self + 8 + i * 8;
        u32 bit = *(u32 *)(ent + 4);
        if (*(u16 *)(self + 38) & (1u << bit)) {
            FUN_02097c78(sub, ent);
            void *pl = FUN_020856bc(*(u32 *)(ent + 0));
            if (pl && FUN_0203ae60(pl)) {
                FUN_020959f8(pl, 1);
                FUN_0209c5a4(sub + 120, *(int *)(ent + 0));
            }
        }
    }
}

/* ============================================================================
 * StageManager PMF Message Dispatch Table Handlers (DAT_020ec2f8[0..14])
 * Enables city area switching (Plaza <-> Guild <-> Sewer/Shop), warps & quests
 * ============================================================================ */
extern int   FUN_020331a0(void *);
extern int   FUN_02093c38(void *, int);
extern void  FUN_02032dfc(void *, void *);
extern int   FUN_0206d47c(void *);
extern int   FUN_02094270(void *);
extern void  FUN_02036094(void *);
extern void  FUN_020360a4(void *, int, int, int);
extern int   FUN_020330dc(void *);
extern int   FUN_02093fa4(int, int, void *, int, void *);
extern void  FUN_0207f3fc(void *);
extern int   FUN_020782e8(void *);
extern int   FUN_0209427c(void *, int);
extern int   FUN_02078294(void *);
extern void  FUN_02093dbc(void *, int, int);
extern void  FUN_02033448(void *, int, int, int, int);
extern int   FUN_02093c5c(void *, int);
extern int   FUN_02093cc8(void *, int, int);
extern void  FUN_02093dfc(void *, int);
extern int   FUN_02094040(int, void *, int, int, int, int);
extern int   FUN_02084ce8(void *);
extern void  FUN_020c193c(int, int, int, int, int);
extern void *FUN_02078310(void);
extern int   FUN_0207f430(void *, void *);
extern int   FUN_02032bd4(void *);
extern void  FUN_020781e0(void *, void *, u16);
extern void  FUN_02078244(void *);
extern int   FUN_02078504(void);
extern void  FUN_02031e4c(void *);
extern void  FUN_02096984(void *);
extern void  FUN_02093ebc(void);

extern void *DAT_02108c68;
extern u8    DAT_0211a3c4[];
extern u8    DAT_0211aa74[];
extern u8    DAT_0211aa8c[];
extern u8    DAT_0211aa9e[];

int FUN_02033130(u8 *self) { return FUN_020331a0(self + 108) ? 1 : 0; }
int FUN_02093cb8(u8 *self, int flag) { return FUN_02093cc8(self, (int)(s8)self[21] + 1, flag); }

void FUN_02093ddc(u8 *self, int arg) {
    u8 key[8];
    FUN_0207f40c(key, 1, 0, 0);
    FUN_02093d24(self, key, arg);
}

void FUN_020b493c(void *dst) { FUN_020316e8(dst, DAT_0211aa9e); }
void *FUN_020b494c(void) { return DAT_0211aa8c; }
u16 FUN_020b4954(void) { return *(u16 *)(DAT_0211aa74 + 40); }

/* [0] Area/block warp inside current map (e.g. Dairon City Plaza <-> Guild <-> Sewer) */
void FUN_0207fb1c(u8 *self, u32 *msg) {
    if (*(u32 *)(self + 8) == 0u) {
        u32 slot = msg[2];
        *(u32 *)(self + 28) = slot;
        if (FUN_02093c38(self, (int)slot)) {
            *(u32 *)(self + 8) = 1u;
        }
    }
}

/* [1] Boss / area-clear / portal trigger */
void FUN_0207fb38(u8 *self, void *msg) {
    u32 info[5];
    (void)msg;
    FUN_02032dfc(info, self);
    if (FUN_0206d45c(info)) {
        void *q = FUN_02031c88(FUN_02031a74());
        if (!q) return;
        s8 area = (s8)self[21];
        if (area < FUN_02094270(q) - 1) {
            u8 pkt[8];
            FUN_02036094(pkt);
            FUN_020360a4(pkt, 7, 8, 4);
            FUN_020bce3c(pkt);
        } else {
            u8 key[4];
            int flag = 1;
            FUN_020316e8(key, self + 20);
            if (FUN_020330dc(self)) {
                FUN_0207f428(key, 0, 0, 0);
                flag = 0;
            }
            if (FUN_02093fa4(5, (int)(s8)self[21], key, flag, (void *)0)) {
                *(u16 *)DAT_0211a3b8 |= 4u;
            }
            *(u16 *)(self + 4) |= 32u;
        }
    } else if (FUN_0206d47c(info)) {
        if (FUN_02093fa4(7, (int)(s8)self[21], self + 20, 1, (void *)0)) {
            *(u16 *)DAT_0211a3b8 |= 4u;
        }
    }
}

/* [2] City/field teleporter / quest transition */
void FUN_0207fc10(u8 *self, u32 *msg) {
    if (*(u32 *)(self + 8) != 0u) return;
    u32 kind = msg[2];
    int ok = 0;
    if (kind == 0u) {
        u8 rec[28];
        FUN_0207f3fc(rec);
        *(u16 *)(rec + 20) = 0;
        if (FUN_020782e8(rec)) {
            u8 key[4];
            FUN_020316e8(key, rec);
            void *q = FUN_02031c88(FUN_02031a74());
            if (q && FUN_0209427c(q, (int)(s8)rec[1]) == 2) {
                key[1] = (u8)((s8)rec[1] - 1);
            }
            if (FUN_02093d24(self, key, 0)) ok = 1;
        } else {
            FUN_02093ddc(self, 0);
            ok = 1;
        }
    } else if (kind == 1u) {
        int qval = -1;
        if (FUN_02084be8(DAT_0211a51c)) {
            u32 info[5];
            FUN_02032dfc(info, self);
            if (FUN_0206d45c(info)) {
                u8 *q = (u8 *)FUN_02031c88(FUN_02031a74());
                if (q) qval = *(int *)(q + 4);
            }
        }
        if (qval < 0) {
            u8 rec[28];
            FUN_0207f3fc(rec);
            *(u16 *)(rec + 20) = 0;
            FUN_02032838(rec, self + 20);
            FUN_02078294(rec);
            FUN_02093dbc(self, 2, 0);
            ok = 1;
        } else {
            FUN_02033448(DAT_02108c68, qval, (int)(s8)DAT_0211a3c4[12], (int)(s8)DAT_0211a3c4[13], 3);
            ok = 1;
        }
    } else if (kind == 2u) {
        if (FUN_02093c5c(self, 1)) ok = 1;
    } else if (kind == 3u) {
        if (FUN_02093c5c(self, 0)) ok = 1;
    }
    *(u32 *)(self + 32) = (u32)ok;
    if (ok) *(u32 *)(self + 8) = 1u;
}

/* [3] Open sub-screen / shop / overlay mode 8 */
void FUN_0207fd8c(u8 *self, u32 *msg) {
    FUN_02093dfc(self, (int)msg[2]);
}

/* [4] Next area / return to city */
void FUN_0207fd38(u8 *self, u32 *msg) {
    if (*(u32 *)(self + 8) != 0u) return;
    if (msg[2] == 2u) {
        u32 tmp[4];
        FUN_020316e8(&tmp[0], msg);
        tmp[1] = 2u;
        tmp[2] = 0u;
        tmp[3] = msg[3];
        FUN_0207fc10(self, tmp);
        *(u16 *)(self + 4) |= 512u;
    } else {
        if (FUN_02093cb8(self, 0)) {
            *(u32 *)(self + 8) = 1u;
        }
    }
}

/* [5] Quest / boss event warp */
void FUN_0207fd98(u8 *self, u32 *msg) {
    if (*(u32 *)(self + 8) != 0u) return;
    u32 kind = msg[2];
    int param = (int)msg[3];
    int flag = (kind == 1u || kind == 2u) ? 1 : 0;
    if (FUN_02094040(param, self + 20, 1, flag, -1, 0)) {
        FUN_02032838(self + 16, self + 20);
        *(u32 *)(self + 8) = 1u;
    }
}

/* [7] Broadcast quest state packet (7,4) */
void FUN_0207fe14(void *self, void *msg) {
    (void)self; (void)msg;
    if (FUN_02084ce8(DAT_0211a51c)) {
        u32 pkt[2];
        FUN_02036094(pkt);
        pkt[1] = 0xffffffffu;
        FUN_020360a4(pkt, 7, 4, 8);
        pkt[1] = *(u32 *)(DAT_0211a3c4 + 8);
        FUN_020bce3c(pkt);
    }
}

/* [8] Telepipe warp */
void FUN_0207fe54(u8 *self, s8 *msg) {
    if (*(u32 *)(self + 8) != 0u) return;
    if (FUN_02033130(self)) {
        FUN_020c193c(0, 5, 0, 0, -1);
        return;
    }
    if (msg[0] == 1) {
        u8 rec[28];
        FUN_0207f3fc(rec);
        *(u16 *)(rec + 20) = 0;
        FUN_02032838(rec, self + 20);
        rec[2] = 0;
        FUN_02078294(rec);
        FUN_02093d9c(self, 0);
        *(u32 *)(self + 8) = 1u;
        return;
    }
    u8 pipe_loc[4], cur_loc[4];
    FUN_020b493c(pipe_loc);
    FUN_0207f40c(cur_loc, 1, 0, 0);
    void *last = FUN_02078310();
    if (last) FUN_02032838(cur_loc, last);
    int bad = 0;
    if (!FUN_0207f430(pipe_loc, cur_loc)) bad = 1;
    s8 blk = (s8)pipe_loc[2];
    if (blk < 0 || FUN_02032bd4(self) <= blk) bad = 1;
    if (bad) return;
    *(u16 *)DAT_0211a3b8 &= ~1u;
    u8 rec[28];
    FUN_0207f3fc(rec);
    *(u16 *)(rec + 20) = 0;
    *(u32 *)(rec + 24) = 0xffffffffu;
    FUN_02032838(rec, pipe_loc);
    void *pos = FUN_020b494c();
    u16 rot = FUN_020b4954();
    FUN_020781e0(rec, pos, rot);
    FUN_02078244(rec);
    if (FUN_02093d24(self, pipe_loc, 0)) {
        *(u32 *)(self + 8) = 1u;
    }
    FUN_020c193c(4, 1, 0, 0, -1);
    *(u16 *)(self + 4) |= 128u;
}

/* [9] Return to Dairon City */
void FUN_0207ff78(u8 *self, s8 *msg) {
    if (*(u32 *)(self + 8) != 0u) return;
    if (msg[0] == 1) {
        u8 rec[28];
        FUN_0207f3fc(rec);
        *(u16 *)(rec + 20) = 0;
        FUN_02032838(rec, self + 20);
        rec[2] = 0;
        FUN_02078294(rec);
        FUN_02093d9c(self, 0);
        *(u32 *)(self + 8) = 1u;
    }
}

/* [12] Enter field area 0 */
void FUN_0208005c(u8 *self, void *msg) {
    (void)msg;
    FUN_02093ddc(self, 0);
}

/* [13] Clear quest & sync */
void FUN_02080068(void *self, void *msg) {
    (void)self; (void)msg;
    if (FUN_02078504()) {
        u8 pkt[8];
        FUN_02036094(pkt);
        FUN_020360a4(pkt, 7, 3, 4);
        FUN_020bce3c(pkt);
        FUN_02031e4c(FUN_02031a74());
        FUN_02096984(FUN_02096488());
    }
}

/* [14] Return from sub-mode 8 to gameplay */
void FUN_0208009c(void *self, void *msg) {
    (void)self; (void)msg;
    FUN_02093ebc();
}

/* ============================================================================
 * Area Unload Reset (FUN_020c6be4), Spatial Interaction Scanner (FUN_02052878),
 * FUN_0204bd24, and ov004 HUD[14] NPC Dialogue Box + ARM9->ov004 bridges
 * ============================================================================ */
void FUN_020c6be4(u8 *self) {
    int i;
    for (i = 0; i < 3; i++) {
        *(u32 *)(self + i * 48 + 44) = 0;
    }
    *(u32 *)(self + 276) = 0;
}

extern void *FUN_020464bc(void);
extern void  FUN_020464c8(void);
extern void  FUN_02046474(void);

void FUN_0204bd24(void) {
    u8 *p = (u8 *)FUN_020464bc();
    if (p) {
        FUN_020464c8();
        FUN_02046474();
    }
    if (p && *(s32 *)(p + 4) == 2) {
        s32 n = *(s32 *)(p + 8) + 1;
        *(s32 *)(p + 8) = n;
        *(s32 *)(p + 4) = (n < 7) ? 1 : 3;
    }
}

extern s16   DAT_020ed83c[];
extern void  FUN_020bf680(void *, void *, int);
extern void  FUN_020be5d4(void *, int, int, void *);
extern void *FUN_020be5ec(void *, int);
extern void  FUN_020bf73c(void *, void *);
extern void  FUN_02052b1c(u32 *, int *);
extern void  FUN_020bc638(u32 *, u32 *);
extern void *FUN_020525a8(void *, void *);

void FUN_02052878(char *self, int *position, int heading) {
    int idx = (heading >> 4) & 0xfff;
    int sine = DAT_020ed83c[2 * idx];
    int cosine = DAT_020ed83c[2 * idx + 1];
    int i, j, delta[2], point[3], dot;
    u32 distance, squared, reciprocal;
    char *node, *candidate;
    if (*(int *)(self + 4) & 1) return;
    ((u8 *)self)[272] = 0;
    for (i = 0; i < 7; i++) {
        *(int *)(self + 124 + 4 * i) = *(int *)(self + 20);
        *(u32 *)(self + 152 + 4 * i) = 0;
        ((u8 *)self)[264 + i] = 255;
    }
    *(u16 *)(self + 24) = (u16)heading;
    *(int *)(self + 8) = position[0];
    *(int *)(self + 12) = position[2];
    FUN_020bf680(self + 32, self + 8, *(int *)(self + 16));
    FUN_020be5d4(FUN_020be450(), *(int *)(self + 120), 0, self + 32);
    node = (char *)FUN_020be5ec(FUN_020be450(), *(int *)(self + 120));
    for (; node; node = *(char **)(node + 4)) {
        candidate = node + 8;
        if (!candidate) continue;
        FUN_020bf73c(candidate + 12, point);
        if (((u8 *)self)[274] == 3) {
            if (!(*(u32 *)(candidate + 52) & 2u)) continue;
        } else {
            if (!(*(u32 *)(candidate + 52) & 1u)) continue;
        }
        delta[1] = point[1] - *(int *)(self + 12);
        delta[0] = point[0] - *(int *)(self + 8);
        FUN_02052b1c(&distance, delta);
        if (delta[0] || delta[1]) {
            FUN_02052b1c(&squared, delta);
            FUN_020bc638(&reciprocal, &squared);
            delta[0] = (int)(((u64)((s64)delta[0] * (s64)(int)reciprocal) + 2048ULL) >> 12);
            delta[1] = (int)(((u64)((s64)delta[1] * (s64)(int)reciprocal) + 2048ULL) >> 12);
        }
        dot = (int)(((u64)((s64)delta[0] * (s64)sine) + 2048ULL) >> 12)
            + (int)(((u64)((s64)delta[1] * (s64)cosine) + 2048ULL) >> 12);
        if (dot <= *(int *)(self + 28) && *(int *)(self + 28) != -4096) continue;
        if (((u8 *)self)[272] < ((u8 *)self)[271]) {
            u8 c = ((u8 *)self)[272];
            *(char **)(self + 152 + 4 * c) = candidate;
            FUN_020525a8(self + 180 + 12 * c, point);
            *(int *)(self + 124 + 4 * c) = (int)distance;
            ((u8 *)self)[272] = (u8)(c + 1);
        } else if (((u8 *)self)[273] < 7 && (int)distance < *(int *)(self + 124 + 4 * ((u8 *)self)[273])) {
            u8 w = ((u8 *)self)[273];
            *(char **)(self + 152 + 4 * w) = candidate;
            FUN_020525a8(self + 180 + 12 * w, point);
            *(int *)(self + 124 + 4 * w) = (int)distance;
        }
        for (i = 0; i < ((u8 *)self)[272]; i++) {
            ((u8 *)self)[264 + i] = 0;
            ((u8 *)self)[273] = 0;
            for (j = 0; j < ((u8 *)self)[272]; j++) {
                if (i == j) continue;
                if (*(int *)(self + 124 + 4 * i) > *(int *)(self + 124 + 4 * j) ||
                    (*(int *)(self + 124 + 4 * i) == *(int *)(self + 124 + 4 * j) && i < j)) {
                    ((u8 *)self)[264 + i]++;
                    if (((u8 *)self)[272] - 1 == ((u8 *)self)[264 + i]) {
                        ((u8 *)self)[273] = (u8)i;
                    }
                }
            }
        }
    }
}

/* ov004 HUD[14] (NPC Dialogue Box bgs_msg2) missing helpers + Exit */
extern u8    DAT_overlay_4__02197f44[];
extern void  FUN_overlay_4__0212be24(void);
extern void *FUN_0205e260(void);
extern void *FUN_0205e464(void);
extern void  FUN_0206557c(u32, void *, s32);
extern void  FUN_020c2c4c(void *);
extern void  FUN_020c2b68(void *);
extern void  FUN_02077b40(void *, void *);

void FUN_overlay_4__0212bcac(void) {
    u32 *g = (u32 *)DAT_overlay_4__02197f44;
    FUN_overlay_4__0212be24();
    if (g[0]) {
        u32 *obj = (u32 *)(unsigned long)g[0];
        u32 *inner = (u32 *)(unsigned long)obj[0];
        if (inner) {
            FUN_0206557c(0, FUN_0205e260(), (s32)inner[20]);
            FUN_0206557c(0, FUN_0205e464(), (s32)inner[21]);
        }
        FUN_020c2c4c((void *)(unsigned long)g[0]);
        FUN_020c2b68((void *)(unsigned long)g[0]);
        FUN_020ba8ac((void *)(unsigned long)g[0]);
        g[0] = 0;
    }
    if (DAT_02108d04) {
        void (**vt)(void *) = *(void (***)(void *))DAT_02108d04;
        if (vt && vt[23]) vt[23](DAT_02108d04);
    }
}

void *FUN_overlay_4__0212bde0(void) {
    return ((void **)DAT_overlay_4__02197f44)[1];
}
void *FUN_0212bde0(void) { return FUN_overlay_4__0212bde0(); }

/* 0x0212be48: Close Online Area-Assembly Gate Ready Panel (HUD[14]) cleanly on cancel/warp (#74).
 * Previously auto-stubbed, leaving players permanently softlocked with frozen movement! */
void FUN_overlay_4__0212be48(void) {
    s32 *hm = (s32 *)FUN_02072af0();
    if (hm && hm[2] == 14) {
        FUN_02072c20(hm, 0, 1);
    }
}
void FUN_0212be48(void) { FUN_overlay_4__0212be48(); }

void FUN_overlay_4__0212be58(u8 *self, s32 target_id) {
    u8 buf[136];
    s32 cnt, i;
    FUN_02077794(buf);
    FUN_02077b40(FUN_02077930(), buf);
    cnt = *(s32 *)(buf + 132);
    if (cnt > 0 && cnt <= 3) {
        for (i = 0; i < cnt; i++) {
            if (*(s32 *)(buf + i * 44 + 12) == target_id) {
                *(u32 *)(self + 8 + (i + 1) * 4) = 1u;
                break;
            }
        }
    }
}
void FUN_0212be58(u8 *self, s32 target_id) { FUN_overlay_4__0212be58(self, target_id); }

void FUN_overlay_4__0212bea4(u8 *self, s32 target_id) {
    u8 buf[136];
    s32 cnt, i;
    FUN_02077794(buf);
    FUN_02077b40(FUN_02077930(), buf);
    cnt = *(s32 *)(buf + 132);
    if (cnt > 0 && cnt <= 3) {
        for (i = 0; i < cnt; i++) {
            if (*(s32 *)(buf + i * 44 + 12) == target_id) {
                *(u32 *)(self + 8 + (i + 1) * 4) = 0u;
                break;
            }
        }
    }
}
void FUN_0212bea4(u8 *self, s32 target_id) { FUN_overlay_4__0212bea4(self, target_id); }

int FUN_overlay_4__0212c108(void) {
    u8 *p = ((u8 **)DAT_overlay_4__02197f44)[1];
    if (p && *(u32 *)(p + 32) != 0u) return 1;
    return 0;
}
int FUN_0212c108(void) { return FUN_overlay_4__0212c108(); }

void FUN_overlay_4__0212c124(u8 *self, u32 val) {
    if (val != *(u32 *)(self + 36)) {
        *(u32 *)(self + 40) = 0u;
    }
    if (val <= 1u) {
        *(u32 *)(self + 36) = val;
    }
}
void FUN_0212c124(u8 *self, u32 val) { FUN_overlay_4__0212c124(self, val); }

/* Forwarding aliases for ARM9 callers that reference ov004 functions unqualified */
extern void  FUN_overlay_4__02129998(void *, int, int);
extern void  FUN_overlay_4__021299fc(int *, int, int *);
extern void  FUN_overlay_4__0212a010(void *, int, int, u16, int);
extern void  FUN_overlay_4__0212a294(void *, int, int, int, int);
extern void  FUN_overlay_4__0212a980(char *, int);
extern void  FUN_overlay_4__0212a9a0(char *, u32);

void  FUN_02129998(void *a, int b, int c) { FUN_overlay_4__02129998(a, b, c); }
void  FUN_021299fc(int *a, int b, int *c) { FUN_overlay_4__021299fc(a, b, c); }
void *FUN_02129ed4(void) { return FUN_overlay_4__02129ed4(); }
void  FUN_0212a010(void *a, int b, int c, u16 d, int e) { FUN_overlay_4__0212a010(a, b, c, d, e); }
void  FUN_0212a294(void *a, int b, int c, int d, int e) { FUN_overlay_4__0212a294(a, b, c, d, e); }
void  FUN_0212a980(char *a, int b) { FUN_overlay_4__0212a980(a, b); }
void  FUN_0212a9a0(char *a, u32 b) { FUN_overlay_4__0212a9a0(a, b); }

/* ============================================================================
 * NPC/Party-AI condition callbacks (D_020f5a0c[0..19], called via FUN_020b7fdc)
 * ============================================================================ */
extern int FUN_0203ae60(void *);
extern int FUN_0207f770(void *);
extern int FUN_0207f79c(void *, int);

int FUN_020b7f34(u8 *actor, int arg) {
    (void)arg;
    if (!actor) return 0;
    return (*(s16 *)(actor + 0x154) >= 10000) ? 1 : 0;
}

int FUN_020b7f50(u8 *actor, int arg) {
    if (!actor) return 0;
    return (FUN_0207f770(actor + 0x158) == arg) ? 1 : 0;
}

int FUN_020b7f74(u8 *actor, int arg) {
    if (!actor) return 0;
    return (FUN_0207f79c(actor + 0x158, arg) > 0) ? 1 : 0;
}

int FUN_020b7f94(u8 *actor, int arg) {
    if (!actor) return 0;
    return (FUN_0207f79c(actor + 0x158, arg) < 0) ? 1 : 0;
}

int FUN_020b7fb4(u8 *actor, int arg) {
    if (!actor) return 0;
    if (arg == 0xe) return FUN_0203ae60(actor);
    return (*(s32 *)(actor + 0x240) == arg) ? 1 : 0;
}

/* Party-AI action callback D_020f4568[0] (called via FUN_02097998) */
extern int  FUN_020b7fdc(int, int);
extern void FUN_02096c64(void *);
extern void FUN_020982d0(void *, void *);
extern void FUN_020972d4(void *, void *, int);
extern void FUN_020971dc(void *, void *);
extern void FUN_02098214(void *, void *, int);
extern void FUN_02097088(void *);

int FUN_020979ec(u8 *self) {
    u8 buf[12];
    if (FUN_020b7fdc(11, **(int **)(self + 8)) == 0) return 0;
    FUN_02096c64(self + 0x24);
    FUN_020982d0(*(void **)(self + 4), *(void **)(self + 0));
    FUN_020972d4(self, buf, 0);
    if (*(s16 *)(buf + 2) == 11 && *(s8 *)(buf + 1) == 1) {
        FUN_020971dc(self, buf + 4);
        FUN_02098214(*(void **)(self + 4), *(void **)(self + 0), 0);
    }
    *(u32 *)(self + 0x34) = 7u;
    *(u32 *)(self + 0x38) = 11u;
    FUN_02097088(self);
    return 1;
}

/* Party-AI target setter (0x020980b8) */
void FUN_020980b8(u8 *self, int slot, int target) {
    if (slot < 0 || slot >= 5) return;
    if (*(u32 *)(self + 0x14 + slot * 4) == 0u) return;
    *(s32 *)(self + 0x28 + slot * 8) = target;
    *(u16 *)(self + 0x2c + slot * 8) = 0u;
}

/* ============================================================================
 * Party-AI state machine table DAT_020fb200[1..14] missing callbacks
 * (init(self, a1, a2), update(self), finish(self, next_kind))
 * ============================================================================ */
extern int  FUN_02098ed0(void *, void *);
extern int  FUN_0209875c(void *, void *, void *, void *, void *);
extern void FUN_020987d0(void *, void *);
extern void FUN_0209882c(void *);
extern int  FUN_02098f20(void *);
extern void FUN_02098bc8(void *);
extern void *FUN_0209854c(void *);
extern void *FUN_02098558(void *);
extern void *FUN_020b7c20(int);
extern unsigned int FUN_0203b3e4(void *);
extern unsigned int FUN_020b9810(int);
extern void FUN_02098a08(void *, int, int);
extern void FUN_02098aa4(void *, int, int);

/* [1].finish */
void FUN_020993ec(u8 *self, int next) {
    (void)next;
    u8 *c = *(u8 **)(self + 0xc);
    u8 *m = *(u8 **)(c + 8);
    *(u32 *)(m + 4) = 0u;
}

/* [2].init */
void FUN_0209dda8(u8 *self, int a1, int a2) {
    (void)a1;
    s8 hi = (s8)((a2 >> 8) & 0xff);
    u8 *c = *(u8 **)(self + 0xc);
    if (hi >= 0 && hi < 4) {
        *(s16 *)(self + 4) = hi;
        *(s16 *)(self + 6) = 0;
        *(u32 *)(*(u8 **)(c + 8) + 4) = 0u;
    } else {
        *(u32 *)(c + 0x30) = 0u;
    }
}

/* [2].finish */
void FUN_0209deb0(u8 *self, int next) {
    (void)next;
    u8 *c = *(u8 **)(self + 0xc);
    u8 *m = *(u8 **)(c + 8);
    *(u32 *)(m + 4) = 0u;
}

/* [3].finish */
void FUN_02099258(u8 *self, int next) {
    if (next != 3 && next != 4) {
        u8 *c = *(u8 **)(self + 0xc);
        u8 *m = *(u8 **)(c + 8);
        *(u32 *)(m + 4) = 0u;
    }
}

/* [4].init */
void FUN_02099e40(u8 *self, int a1, int a2) {
    (void)a1; (void)a2;
    u8 pos[12], out[12];
    if (FUN_02098ed0(self, pos)) {
        u8 *c = *(u8 **)(self + 0xc);
        if (FUN_0209875c(*(void **)(c + 8), out, self + 8, pos, DAT_020fc958)) {
            FUN_020987d0(*(void **)(c + 8), out);
        } else {
            FUN_0209882c(*(void **)(c + 8));
        }
    }
}

/* [4].update */
void FUN_02099e84(u8 *self) {
    u8 *c = *(u8 **)(self + 0xc);
    if (!FUN_02098f20(self)) {
        *(u32 *)(c + 0x30) = 0u;
        return;
    }
    s32 t = *(s32 *)(self + 8) - 1;
    *(s32 *)(self + 8) = t;
    if (t > 0) FUN_02098bc8(*(void **)(c + 8));
    else *(u32 *)(c + 0x30) = 0u;
}

/* [4].finish */
void FUN_02099eb4(u8 *self, int next) {
    if (next != 3 && next != 4) {
        u8 *c = *(u8 **)(self + 0xc);
        u8 *m = *(u8 **)(c + 8);
        *(u32 *)(m + 4) = 0u;
    }
}

/* [5].update */
void FUN_02099088(u8 *self) {
    u8 *c = *(u8 **)(self + 0xc);
    s32 t = *(s32 *)(self + 8) - 1;
    *(s32 *)(self + 8) = t;
    if (t > 0) FUN_02098bc8(*(void **)(c + 8));
    else *(u32 *)(c + 0x30) = 0u;
}

/* [5].finish */
void FUN_020990a8(u8 *self, int next) {
    if (next != 5) {
        u8 *c = *(u8 **)(self + 0xc);
        u8 *m = *(u8 **)(c + 8);
        *(u32 *)(m + 4) = 0u;
    }
}

/* [6].update */
void FUN_0209c998(u8 *self) {
    s32 t = *(s32 *)(self + 8) - 1;
    *(s32 *)(self + 8) = t;
    if (t <= 0) {
        u8 *c = *(u8 **)(self + 0xc);
        *(u32 *)(c + 0x30) = 0u;
    }
}

/* [6].finish */
void FUN_0209c9ac(u8 *self, int next) { (void)self; (void)next; }

/* [7].init */
void FUN_0209e3c8(u8 *self, int a1, int a2) { (void)a1; *(s32 *)(self + 4) = a2; }

/* [7].finish */
void FUN_0209e408(u8 *self, int next) { (void)self; (void)next; }

/* [8].init */
void FUN_020c66d0(u8 *self, int a1, int a2) { (void)a1; (void)a2; *(u32 *)(self + 8) = 0u; }

/* [8].finish */
void FUN_020c67cc(u8 *self, int next) { (void)self; (void)next; }

/* [9].init */
void FUN_020c67d0(u8 *self, int a1, int a2) { (void)a1; (void)a2; *(u32 *)(self + 8) = 0u; }

/* [9].finish */
void FUN_020c6918(u8 *self, int next) { (void)self; (void)next; }

/* [10].init */
void FUN_020c6c44(u8 *self, int a1, int a2) {
    (void)a1; (void)a2;
    *(u32 *)(self + 8) = 0u;
    u8 *c = *(u8 **)(self + 0xc);
    FUN_0209882c(*(void **)(c + 8));
}

/* [10].update */
void FUN_020c6c54(u8 *self) {
    u8 *c = *(u8 **)(self + 0xc);
    u8 *actor = (u8 *)FUN_02098558(*(void **)(c + 8));
    if (!actor) return;
    if ((*(u32 *)(actor + 0x2b4) & 4u) == 0u) {
        *(u32 *)(c + 0x30) = 0u;
        *(u32 *)(c + 0x50) |= 4u;
    }
}

/* [10].finish */
void FUN_020c6c8c(u8 *self, int next) { (void)self; (void)next; }

/* [11].init */
void FUN_0209f410(u8 *self, int a1, int a2) { (void)self; (void)a1; (void)a2; }

/* [11].finish */
void FUN_0209f47c(u8 *self, int next) { (void)self; (void)next; }

/* [12].finish */
void FUN_020b78c4(u8 *self, int next) {
    (void)next;
    u8 *c = *(u8 **)(self + 0xc);
    u8 *m = *(u8 **)(c + 8);
    *(u32 *)(m + 4) = 0u;
}

/* [13].init */
void FUN_020b982c(u8 *self, int a1, int a2) {
    (void)a1;
    s8 lo = (s8)(a2 & 0xff);
    s8 hi = (s8)((a2 >> 8) & 0xff);
    u8 *c = *(u8 **)(self + 0xc);
    if (lo != 5) {
        *(u32 *)(c + 0x30) = 0u;
        return;
    }
    u8 *actor = (u8 *)FUN_0209854c(*(void **)(c + 8));
    if (actor) {
        u32 w1 = *(u32 *)(actor + 0x1a4);
        u32 w2 = *(u32 *)(actor + 0x1a8);
        int sum = ((s32)(w2 & 0x7f000000u) >> 24)
                + ((s32)(w1 & 0x000007f0u) >> 4)
                + ((s32)(w1 & 0x01fc0000u) >> 18)
                + ((s32)(w1 & 0x0003f800u) >> 11);
        if (sum < 10) {
            *(u32 *)(c + 0x30) = 0u;
            return;
        }
        if (FUN_020b7f34(actor, 0) == 0) return;
        if (hi == 1) {
            void *t = FUN_020b7c20(*(int *)(c + 0xc));
            if (t && FUN_0203b3e4(t) == 0u) {
                *(u32 *)(c + 0x30) = 0u;
                return;
            }
        }
    }
    u16 kind;
    if (hi == 0) {
        kind = 5;
        *(u32 *)(self + 8) = FUN_020b9810(5);
        FUN_02098a08(*(void **)(c + 8), *(int *)(c + 0xc), 5);
    } else {
        kind = 8;
        *(u32 *)(self + 8) = 1u;
        FUN_02098aa4(*(void **)(c + 8), *(int *)(c + 0xc), 1);
    }
    *(u16 *)(self + 4) = kind;
    *(s16 *)(self + 6) = -1;
}

/* [14].finish */
void FUN_020c6d5c(u8 *self, int next) { (void)self; (void)next; }

/* ============================================================================
 * Enemy Wave / Encounter Manager (DAT_020f9798) + room transition cleanup
 * ============================================================================ */
extern u8    g_arm9_mem[];
extern void *DAT_02108d5c;
extern void  FUN_020656b8(void *, int, u32);
extern void  FUN_020728ec(void *);
extern void  FUN_02074d68(void *, int, int);
extern void *FUN_0203ff68(void *, int);
extern int   FUN_0204002c(void *, int);
extern void *FUN_02040320(void *, int);
extern u32   FUN_0206e3f0(void *, int);
extern void  FUN_02035598(void *);
extern void  FUN_02036ac8(void *);
extern void  FUN_02036348(void *, void *, void *);
extern void  FUN_0205c8cc(const void *, void *);
extern int   FUN_0205c7ac(const void *, const void *);
extern u16   FUN_0205cc08(int);
extern void  FUN_0205c7e8(const void *, const void *, void *);
extern void  FUN_0206e1c8(void *);
extern void  FUN_02036094(void *);
extern u32   FUN_02035b60(u32);
extern void  FUN_020bce3c(void *);
extern void  FUN_0206e19c(void *);

/* Compute enemy actor ID from wave entry pointer */
u32 FUN_020511e8(u8 *self, u8 *entry) {
    u32 base = *(u32 *)(self + 0x10);
    return (((u32)(unsigned long)entry - base) >> 3) + 4u;
}

/* Queue enemy model slot for async load */
void FUN_0203fa8c(u8 *self, int enemy_id) {
    int i;
    if (FUN_0204002c(self, enemy_id)) return;
    for (i = 0; i < 3; i++) {
        s32 *slots = *(s32 **)(self + 0x0c);
        if (slots[i] == -1) {
            u8 *arr = *(u8 **)(self + 0x04);
            if (*(u32 *)(arr + i * 0x34 + 0x10) == 0u) {
                slots[i] = enemy_id;
                return;
            }
        }
    }
}

/* Check if enemy model manager still has pending loads */
int FUN_0203fac4(u8 *self) {
    int i;
    u8 *p0 = *(u8 **)self;
    if (p0 && *(u32 *)(p0 + 0x78) != 0u) return 1;
    if (*(s32 *)(self + 0x10) >= 0) return 1;
    for (i = 0; i < 3; i++) {
        s32 *slots = *(s32 **)(self + 0x0c);
        if (slots[i] != -1) return 1;
    }
    return 0;
}

/* DAT_020f9798[1].exit */
void FUN_0206db94(u8 *self) {
    void *p = *(void **)(self + 0x60);
    if (p) {
        FUN_020ba8ac(p);
        *(void **)(self + 0x60) = (void *)0;
    }
}

/* DAT_020f9798[2].enter */
void FUN_0206dd98(u8 *self) {
    s32 i, count;
    FUN_020728ec(self + 0x74);
    u8 *sub = (u8 *)FUN_020ba894(0x4c);
    *(u8 **)(self + 0x64) = sub;
    FUN_020656b8(sub, 0, 0x4c);
    u32 idx = *(u32 *)(self + 0x4c);
    u8 *rec = *(u8 **)self + idx * 8;
    s8 which = *(s8 *)(rec + 4);
    *(s32 *)(self + 0x50) = (s32)which;
    s32 item_idx = (s32)*(s16 *)rec + (s32)which;
    u8 *item = *(u8 **)(self + 8) + item_idx * 12;
    FUN_02074d68(DAT_02108d5c, (s32)*(s8 *)(item + 6), (s32)*(s8 *)(item + 7));
    u8 *waves = *(u8 **)(self + 0x10) + ((s32)*(s16 *)(item + 2)) * 8;
    count = (s32)*(s8 *)(item + 1);
    for (i = 0; i < count; i++) {
        FUN_0203fa8c((u8 *)DAT_02108d5c, (s32)*(s8 *)(waves + i * 8));
    }
    *(u32 *)sub = 0u;
}

/* Wave spawner state 0: wait for enemy models & load their sound banks */
void FUN_0206ded8(u8 *self) {
    s32 ids[3] = { -1, -1, -1 };
    s32 n_unique = 0, i, j;
    if (FUN_0203fac4((u8 *)DAT_02108d5c)) return;
    u32 idx = *(u32 *)(self + 0x4c);
    u8 *rec = *(u8 **)self + idx * 8;
    s32 item_idx = (s32)*(s16 *)rec + *(s32 *)(self + 0x50);
    u8 *item = *(u8 **)(self + 8) + item_idx * 12;
    u8 *waves = *(u8 **)(self + 0x10) + ((s32)*(s16 *)(item + 2)) * 8;
    s32 count = (s32)*(s8 *)(item + 1);
    for (i = 0; i < count; i++) {
        s32 eid = (s32)*(s8 *)(waves + i * 8);
        if (eid == -1) continue;
        int dup = 0;
        for (j = 0; j < 3; j++) {
            if (ids[j] == eid) { dup = 1; break; }
        }
        if (!dup && n_unique < 3) ids[n_unique++] = eid;
    }
    for (i = 0; i < n_unique; i++) {
        u8 *res = (u8 *)FUN_0203ff68(DAT_02108d5c, ids[i]);
        if (res && *(u8 **)res) {
            u32 snd_id = *(u32 *)(*(u8 **)res + 0x14);
            FUN_020c1a78(snd_id, 4);
        }
    }
    **(u32 **)(self + 0x64) = 1u;
}

/* Wave spawner state 2: instantiate enemies at spawn points facing player */
void FUN_0206df94(u8 *self) {
    u32 idx = *(u32 *)(self + 0x4c);
    u8 *rec = *(u8 **)self + idx * 8;
    s32 item_idx = (s32)*(s16 *)rec + *(s32 *)(self + 0x50);
    u8 *item = *(u8 **)(self + 8) + item_idx * 12;
    u8 *wave = *(u8 **)(self + 0x10) + ((s32)*(s16 *)(item + 2)) * 8;
    u8 *pts = (u8 *)FUN_02040320(DAT_02108d5c, (s32)*(s8 *)(item + 4));
    s32 count = (s32)*(s8 *)(item + 1);
    s32 i;
    for (i = 0; i < count; i++, wave += 8) {
        if ((*(s8 *)(wave + 2) & 1) != 0) continue;
        s32 eid = (s32)*(s8 *)(wave + 0);
        u32 actor_id = FUN_020511e8(self, wave);
        u32 *arr = (u32 *)(*(u8 **)(self + 0x64) + 4);
        u8 *enemy = (u8 *)(unsigned long)FUN_0206e3f0((void *)(unsigned long)actor_id, eid);
        arr[i] = (u32)(unsigned long)enemy;
        if (!enemy) continue;
        if ((*(s8 *)(wave + 2) & 2) != 0) {
            *(u32 *)(enemy + 0x94) |= 0x10u;
        }
        FUN_02035598(enemy);
        FUN_02036ac8(enemy);
        s32 pt_idx = (s32)*(s8 *)(wave + 1);
        s32 pos[3] = { 0, 0, 0 };
        if (pts) {
            pos[0] = *(s32 *)(pts + pt_idx * 12 + 0);
            pos[1] = 0;
            pos[2] = *(s32 *)(pts + pt_idx * 12 + 4);
        }
        *(s32 *)(enemy + 0x38) = pos[0];
        *(s32 *)(enemy + 0x3c) = pos[1];
        *(s32 *)(enemy + 0x40) = pos[2];
        if (DAT_02108d04) {
            s32 ppos[3], diff[3], dir[3], cross[3];
            FUN_020345f0(ppos, (s32 *)((u8 *)DAT_02108d04 + 0x9c));
            FUN_02036348(diff, ppos, pos);
            dir[0] = diff[0]; dir[1] = diff[1]; dir[2] = diff[2];
            if (dir[0] != 0 || dir[1] != 0 || dir[2] != 0) {
                FUN_0205c8cc(dir, dir);
            }
            u32 *gflag = (u32 *)(g_arm9_mem + (0x0211a1f0u - 0x02000000u));
            s32 *zaxis = (s32 *)(g_arm9_mem + (0x020f978cu - 0x02000000u));
            if ((*gflag & 1u) == 0u) {
                zaxis[0] = 0; zaxis[1] = 0; zaxis[2] = 0x1000;
                *gflag |= 1u;
            }
            u16 ang = FUN_0205cc08(FUN_0205c7ac(zaxis, dir));
            FUN_0205c7e8(zaxis, dir, cross);
            if (cross[1] < 0) {
                ang = (u16)(0x10000u - (u32)ang);
            }
            *(u16 *)(enemy + 0x44) = ang;
        }
    }
    FUN_0206e1c8(self);
    if (*(u32 *)(self + 0x54) != 0u) {
        u8 pkt[12];
        FUN_02036094(pkt);
        FUN_020360a4(pkt, 4, 4, 12);
        pkt[4] = (u8)*(u32 *)(self + 0x4c);
        pkt[5] = 0; pkt[6] = 0; pkt[7] = 0;
        u32 seed = FUN_02035b60(0);
        *(u32 *)(pkt + 8) = seed;
        FUN_020bce3c(pkt);
        u8 *sub = *(u8 **)(self + 0x64);
        *(u32 *)(sub + 0x38) = 0x96u;
        *(u32 *)(sub + 0x44) = seed;
        *(u32 *)sub = 3u;
    } else {
        **(u32 **)(self + 0x64) = 4u;
    }
    *(u32 *)(self + 0x54) = 0u;
}

/* Wave spawner state 3: multiplayer sync timer */
void FUN_0206e174(u8 *self) {
    u8 *sub = *(u8 **)(self + 0x64);
    s32 t = *(s32 *)(sub + 0x38) - 1;
    *(s32 *)(sub + 0x38) = t;
    if (*(u32 *)(sub + 0x3c) != 0u || t <= 0) {
        *(u32 *)sub = 4u;
    }
}

extern void  FUN_020360b8(void *);

/* DAT_020f9798[2].update */
void FUN_0206de0c(u8 *self) {
    u32 *sub = *(u32 **)(self + 0x64);
    if (!sub) return;
    if (*sub == 4u) {
        u32 dbg = psz_host_debug_flags();
        /* Universal Boss-Intro Cutscene Lock Guard: skip Key 5/3 while cutscene camera/lock is active */
        if ((dbg & 3u) && !(DAT_0210e24c && (*(u32 *)((u8 *)DAT_0210e24c + 0x68) & 1u) != 0u)) {
            u8 **slots = (u8 **)((u8 *)sub + 4);
            int i;
            for (i = 0; i < 8; i++) {
                u8 *p = slots[i];
                u8 *res_tbl;
                s32 enemy_id = -1;
                if (!p) continue;
                if ((*(u32 *)(p + 8) & 1u) != 0u) continue;
                if (*(s32 *)(p + 52) <= 0) continue;
                res_tbl = *(u8 **)(p + 20);
                if (res_tbl && *(u8 **)res_tbl) {
                    enemy_id = (s32)(**(u8 **)res_tbl);
                }
                /* Multi-phase boss guard: Octo Diablo (id=62) must transition to Phase 2
                 * (owner+0xd4==1 and ai+0xf8==1) before lethal Cat 4,1 can kill him. */
                if (enemy_id == 62) {
                    u8 *ai = *(u8 **)(p + 16);
                    s32 in_phase2 = (*(s32 *)(p + 0xd4) != 0) && ai && (*(s32 *)(ai + 0xf8) != 0);
                    if (!in_phase2) {
                        s32 half_hp = (s32)(*(s16 *)(p + 24)) / 2;
                        if (dbg & 2u) {
                            /* Key 5 in Phase 1: drop HP to half to cleanly trigger Phase 2 */
                            if (*(s32 *)(p + 52) > half_hp) *(s32 *)(p + 52) = half_hp;
                        } else if ((dbg & 1u) && *(s32 *)(p + 52) > half_hp + 1) {
                            /* Key 3 in Phase 1: leave 1 HP above Phase 2 threshold */
                            *(s32 *)(p + 52) = half_hp + 1;
                        }
                        continue;
                    }
                }
                /* Mother Trinity (id=66): skip in Phase 1 (owner+0xd4 bit 1 clear) so 1st Key 5
                 * kills the 3 Trinity Pieces (id=67) and triggers her Phase 2 descent cleanly. */
                if (enemy_id == 66) {
                    if ((*(u32 *)(p + 0xd4) & 2u) == 0u) continue;
                }
                /* Humilias (id=63) & Chaos & Mobius (id=65): skip during intro or dying state */
                if (enemy_id == 63 || enemy_id == 65) {
                    u8 *ai = *(u8 **)(p + 16);
                    if (ai && (*(void **)(ai + 8) == *(void **)(ai + 0x64) ||
                               (*(u32 *)(ai + 0x2c) & 1u) != 0u ||
                               *(void **)(ai + 8) == *(void **)(ai + 0x68))) {
                        continue;
                    }
                }
                /* Dark Falz (id=68): skip during intro or dying state */
                if (enemy_id == 68) {
                    u8 *ai = *(u8 **)(p + 16);
                    if (ai && (*(void **)(ai + 8) == *(void **)(ai + 48) ||
                               (*(u32 *)(ai + 0x2c) & 1u) != 0u)) {
                        continue;
                    }
                }
                if (dbg & 2u) {
                    /* F5: Send real lethal Cat 4,1 damage packet so drops/EXP/wave-clear trigger cleanly */
                    u32 packed[6];
                    FUN_02036094(packed);
                    FUN_020360a4(packed, 4, 1, 24);
                    packed[1] = *(u32 *)(p + 12);
                    packed[2] = (9999u & 0x3fffu) | (DAT_02108c64 ? (((u32)((u8 *)DAT_02108c64)[21]) << 14) : 0u);
                    FUN_020360b8(packed + 3);
                    if (DAT_02108d04) {
                        packed[3] = *(u32 *)((u8 *)DAT_02108d04 + 0xfcu);
                        ((s8 *)(packed + 3))[10] = 1;
                    }
                    FUN_020bce3c(packed);
                } else if ((dbg & 1u) && *(s32 *)(p + 52) > 1) {
                    /* F3: Clamp enemy HP to 1 for one-hit kills */
                    *(s32 *)(p + 52) = 1;
                }
            }
        }
    }
    switch (*sub) {
    case 0: FUN_0206ded8(self); break;
    case 1: *sub = 2u; break;
    case 2: FUN_0206df94(self); break;
    case 3: FUN_0206e174(self); break;
    case 4: FUN_0206e19c(self); break;
    default: break;
    }
}

/* ============================================================================
 * 3-hit melee combo callbacks (0x0206ec38 / 0x0206ed5c / 0x0206ee80)
 * ============================================================================ */
void FUN_0206ec38(u8 *self) {
    if (!self) return;
    u32 id = *(u32 *)(self + 0xfc);
    int flag = (int)*(s8 *)(self + 0x141);
    u32 arg3 = *(u32 *)(self + 0xd4);
    int mode = ((*(u32 *)(self + 0xf8) & 0x80u) != 0u) ? 5 : 0;
    FUN_020b49dc(id, mode, flag, arg3);
}

void FUN_0206ed5c(u8 *self) {
    if (!self) return;
    u32 id = *(u32 *)(self + 0xfc);
    int flag = (int)*(s8 *)(self + 0x141);
    u32 arg3 = *(u32 *)(self + 0xd4);
    int mode = ((*(u32 *)(self + 0xf8) & 0x80u) != 0u) ? 6 : 1;
    FUN_020b49dc(id, mode, flag, arg3);
}

void FUN_0206ee80(u8 *self) {
    if (!self) return;
    u32 id = *(u32 *)(self + 0xfc);
    int flag = (int)*(s8 *)(self + 0x141);
    u32 arg3 = *(u32 *)(self + 0xd4);
    int mode = ((*(u32 *)(self + 0xf8) & 0x80u) != 0u) ? 7 : 2;
    FUN_020b49dc(id, mode, flag, arg3);
}

/* ============================================================================
 * ARM9 Equip / Mag Helpers (0x020a1120, 0x020ac684, 0x020ac7ec)
 * ============================================================================ */
extern void *FUN_02086e3c(void);
extern void *FUN_0208724c(void *);
extern void *FUN_020b00ac(void *, int);
extern void  FUN_02039534(void *, void *);
extern void  FUN_0203a6f8(void *, void *);
extern int   FUN_0203b6c4(void *);
extern u32   FUN_020b054c(void *, int);
extern void  FUN_0208d748(void *, int, void *);
extern void  FUN_0204f0c4(int, void *, int);
extern int   FUN_020b0648(void *, int);
extern void  FUN_0203a850(void *, void *, int);

void FUN_020a1120(void) {
    u8 *p = (u8 *)FUN_0208724c(FUN_02086e3c());
    if (p) *(u16 *)(p + 0x648) |= 0x40u;
}

void FUN_020ac684(u8 *player, int slot) {
    if (FUN_0203ae60(player)) return;
    void *item = FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, slot);
    FUN_02039534(player + 0x180, item);
    FUN_0203a6f8(player, player + 0x180);
    if (!FUN_0203b6c4(player)) {
        *(u32 *)(player + 0x240) = 0x18u;
    }
    FUN_020b054c(FUN_02086e3c(), slot);
    FUN_0208d748(player + 0x24c, *(int *)(player + 0xfc), player + 0x180);
    FUN_0204f0c4(*(int *)(player + 0xfc), player + 0x180, 0);
}

void FUN_020ac7ec(u8 *player, int slot) {
    if (FUN_0203ae60(player)) return;
    void *item = FUN_020b00ac((u8 *)FUN_02086e3c() + 0x10, slot);
    FUN_02039534(player + 0x1a0, item);
    FUN_020b0648(FUN_02086e3c(), slot);
    FUN_0203a850(player, player + 0x1a0, 1);
    FUN_0208d748(player + 0x24c, *(int *)(player + 0xfc), player + 0x1a0);
    FUN_0204f0c4(*(int *)(player + 0xfc), player + 0x1a0, 2);
}

/* Async text-table load callback (item/text/name.bin, info.bin, enemy/names.bin) */
void FUN_0209e218(void *arg) {
    if (!arg) return;
    u8 **self = (u8 **)arg;
    u8 *buf = self[0];
    if (!buf) return;
    u16 n0 = *(u16 *)buf;
    u8 *p1 = buf + 2;
    self[1] = p1;
    u8 *p2_hdr = p1 + (u32)n0 * 2u;
    u16 n1 = *(u16 *)p2_hdr;
    u8 *p2 = p2_hdr + 2;
    self[2] = p2;
    self[3] = p2 + (u32)n1 * 2u;
}

/* Async xfexpl.zarc description-load completion callback (0x0209e164, #101).
 * Clears the pending flag at DAT_0211a624[+112] so Field shops (Cake/Pizza) and
 * Field Item/HUD descriptions resolve instead of returning "No description." */
extern u8 *DAT_0211a624;
void FUN_0209e164(void *arg) {
    u8 *p = DAT_0211a624;
    if (p && *(void **)(p + 8) && *(void **)(p + 8) == arg) {
        *(s32 *)(p + 112) = 0;
    }
}

/* ============================================================================
 * Animation-event table DAT_020f8c64[0..4] callbacks (called by FUN_0204123c)
 * Exact 3-arg signature: void (void *self, void *rec, void *slot)
 * ============================================================================ */
extern int  FUN_02072650(void *, int, int, int);
extern void FUN_02072724(void *, int);
extern void FUN_02075fa4(void *, void *, void *);

void FUN_02075f80(void *self, u8 *rec, u8 *slot) {
    s8 v = *(*(s8 **)(rec + 0x0c));
    *(s32 *)(slot + 4) = FUN_02072650(self, (int)v, 0, 0);
    FUN_02075fa4(self, rec, slot);
}

void FUN_02076158(void *self, void *rec, u8 *slot) {
    (void)rec;
    FUN_02072724(self, *(s32 *)(slot + 4));
}

void FUN_020b9a1c(u8 *self, void *rec, u8 *slot) {
    (void)rec;
    if (*(s32 *)(slot + 0x0c) != -1) {
        *(s32 *)(self + 0xc0) = -1;
    }
}

void FUN_02083608(void *self, u8 *arg, void *slot) {
    (void)slot;
    s8 *record = *(s8 **)(arg + 12);
    void (**table)(void *, int) = *(void (***)(void *, int))self;
    if (table && table[11]) table[11](self, (int)record[0]);
}

void FUN_02083618(void *self, u8 *arg, u8 *value) {
    s8 *record = *(s8 **)(arg + 12);
    void (**table)(void *, int, void *) = *(void (***)(void *, int, void *))self;
    if (table && table[12]) table[12](self, (int)record[0], value + 16);
}

void FUN_0208362c(void *self, u8 *arg, u8 *value) {
    s8 *record = *(s8 **)(arg + 12);
    void (**table)(void *, int, void *) = *(void (***)(void *, int, void *))self;
    if (table && table[13]) table[13](self, (int)record[0], value + 16);
}

void FUN_02083640(void *self, u8 *arg, u8 *value) {
    s8 *record = *(s8 **)(arg + 12);
    void (**table)(void *, int, void *) = *(void (***)(void *, int, void *))self;
    if (table && table[14]) table[14](self, (int)record[0], value + 16);
}

/* Player melee attack hitbox/damage trigger callback (0x02094f8c) */
extern int  FUN_020855bc(int);
extern void FUN_02095318(void *, int);

void FUN_02094f8c(u8 *self, int slot) {
    if (self && FUN_020855bc(*(int *)(self + 0xfc)) == 3) {
        FUN_02095318(self, slot);
    }
}

/* ============================================================================
 * 6 small ARM9 Field HUD[0] widget helpers
 * ============================================================================ */
extern s32 FUN_0207441c(void *, void *, void *);

s32 FUN_0207386c(void *a0, void *a1) {
    if ((s8)DAT_0211a210[4] == 3) {
        void *mgr = *(void **)(DAT_0211a210 + 0x28);
        if (mgr) return FUN_0207441c(mgr, a0, a1);
    }
    return 0;
}

s32 FUN_02077a90(u8 *self) {
    s32 prev = *(s32 *)(self + 0x110);
    *(s32 *)(self + 0x110) = 0;
    return prev;
}

void *FUN_02077c18(u8 *self, s32 slot) {
    s32 set = *(s32 *)(self + 0xd4);
    if (slot < 0 || slot >= 3) return self + 0xd8 + set * 0x18;
    return self + 0xd8 + set * 0x18 + slot * 8;
}

void *FUN_02077c44(u8 *self, s32 set, s32 slot) {
    if (slot < 0 || slot >= 3) return self + 0xd8 + (*(s32 *)(self + 0xd4)) * 0x18;
    if (set < 0 || set >= 2) return self + 0xd8;
    return self + 0xd8 + set * 0x18 + slot * 8;
}

void *FUN_020ac3f0(u8 *player) {
    if (*(s16 *)(player + 0xd8c) > 0) return player + 0xbb0;
    return (void *)0;
}

void FUN_020b76b4(u8 *self, s32 kind, u32 angle) {
    if (!DAT_02108c64) return;
    s32 area = (s32)*(s8 *)((u8 *)DAT_02108c64 + 0x16);
    int i;
    for (i = 0; i < 20; i++) {
        u8 *ent = self + i * 0x14;
        if (*(s32 *)(ent + 0x0c) == area) {
            *(u16 *)(ent + 0x1e) = (u16)angle;
            if (kind == 2) ent[0x1d] |= 1u;
            else if (kind == 3) ent[0x1d] |= 2u;
            else if (kind == 10) ent[0x1d] |= 8u;
            else if (kind == 11) ent[0x1d] |= 4u;
            return;
        }
    }
}

/* ============================================================================
 * Missing ARM9 effect-destroy (FUN_0204b3ac), async-load (FUN_020ba0c8),
 * and array-ctor (FUN_0200c2dc) callbacks.
 *
 * CRITICAL: FUN_0204b070/FUN_0204b0cc invoke effect-destroy callbacks via
 * `void (*)(u32, u32)` when an effect finishes and is freed; stubbing them
 * left dangling effect pointers (e.g. s+0x8c in FUN_0203649c) that kept
 * writing world coordinates into freed/reused heap blocks!
 * ============================================================================ */
extern void *FUN_0207501c(void *, int);
extern void *FUN_02075080(void *);
extern void  FUN_0204a8c4(void *, void *, u32, int);
extern void  FUN_0204b3c0(void *, int);
extern int   FUN_0204dab0(int);
extern int   FUN_0204dac4(int);
extern int   FUN_02078198(int);
extern void  FUN_0207a5b4(void *);
extern void *FUN_020be450(void);
extern int   FUN_020beccc(void *, int, int, int, int);
extern void  FUN_020be4f8(void *, u32, int);
extern u8    DAT_020f2a78[];
extern void *DAT_0211a628;

/* 0x02036864: Status-effect destroy callback (FUN_0203649c) */
void FUN_02036864(void *s, u32 unused) {
    (void)unused;
    if (s) *(u32 *)((u8 *)s + 0x8c) = 0u;
}

/* 0x0203bc80: Player aura/attack effect destroy callback (FUN_0203a258 / FUN_0203a594) */
void FUN_0203bc80(void *s, u32 unused) {
    (void)unused;
    if (s) *(u32 *)((u8 *)s + 0x1c4) = 0u;
}

/* 0x0203bc90: Player charge/buff effect destroy callback (FUN_0203b6e4) */
void FUN_0203bc90(void *s, u32 unused) {
    (void)unused;
    if (s) *(u32 *)((u8 *)s + 0x1c8) = 0u;
}

/* 0x020750c0: Effect-pool slot destroy callback (FUN_02074fc4) */
void FUN_020750c0(void *self, u32 handle) {
    void *rec = FUN_0207501c(self, (int)handle);
    if (rec) FUN_02075080(rec);
}

/* 0x020b1cfc: Weapon/tech effect destroy callback (FUN_020b0aa0 / 020b15bc / 020b18c0) */
void FUN_020b1cfc(void *s, u32 idx) {
    if (s && idx < 3u) {
        *(u32 *)((u8 *)s + 0x7c + idx * 4u) = 0u;
    }
}

/* 0x0207cb24: Drop-box / item-spawn effect destroy callback (FUN_0207c7f4) */
void FUN_0207cb24(void *s, u32 unused) {
    u8 *p = (u8 *)s;
    (void)unused;
    if (!p) return;
    *(u32 *)(p + 0x17c) = 0u;
    *(u32 *)(p + 0xe4) &= ~1u;
    FUN_0204a8c4((void *)3, (void *)0x0e, (u32)(unsigned long)(p + 0x5c), -1);
    FUN_0204b3c0(p, 5);
    {
        int id = *(int *)(p + 0xe8);
        if (FUN_0204dab0(id) || FUN_0204dac4(id) || FUN_02078198(id)) {
            u32 tmp[3];
            u8  buf[8];
            const u32 *src = (const u32 *)DAT_020f2a78;
            tmp[0] = src[0];
            tmp[1] = src[1];
            tmp[2] = src[2];
            if (FUN_02078198(id)) {
                tmp[0] = 2u;
                tmp[1] = 1u;
            }
            FUN_0200c938(buf, 8);
            *(int *)(buf + 4) = id;
            FUN_0207a5b4(p);
            {
                void *mgr = FUN_020be450();
                int h = FUN_020beccc(mgr, (int)(unsigned long)(p + 0x144), 1,
                                     (int)(unsigned long)tmp, (int)(unsigned long)buf);
                *(int *)(p + 0x178) = h;
                FUN_020be4f8(FUN_020be450(), (u32)h, 0);
            }
        }
    }
}

/* 0x0209f060: Async NPC chat-words file load completion callback (FUN_0209f014) */
void FUN_0209f060(void *unused) {
    (void)unused;
    if (DAT_0211a628) {
        *(u32 *)((u8 *)DAT_0211a628 + 8) = 2u;
    }
}

/* 0x02043c58 / 0x0209ab6c / 0x02081534: __construct_new_array element ctors */
void FUN_02043c58(void *p) { (void)p; }
void FUN_0209ab6c(void *p) { *(u8 *)p = 0u; }
void FUN_02081534(void *p) {
    u32 *dst = (u32 *)p;
    const u32 *src = (const u32 *)DAT_020fc958;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = 0u;
    *(u16 *)((u8 *)p + 0x10) = 0u;
}

/* 0x020b4700: Tail-call veneer to FUN_020b48d8 (clear active telepipes on quest end/cancel) */
extern void FUN_020b48d8(void);
void FUN_020b4700(void) {
    FUN_020b48d8();
}

/* ============================================================================
 * Stage Object Constructors caught by full-story verification:
 *   - FUN_02092b40 (+ FUN_02093524): Ozette Wetlands stage object (416 bytes)
 *   - FUN_020a3b68: Arca Plant rotating hazard/turret stage object (380 bytes)
 * ============================================================================ */
typedef struct { s32 x, y, z; } ObjVec3;
typedef struct {
    ObjVec3 v;
    u16 a;
    s32 b, c, d, e, f, g, h;
    u16 i;
} ObjParams2700;

extern void *FUN_0203020c(void *, void *, int);
extern u32   FUN_0203068c(void *);
extern void *FUN_0209a3d4(void *, u32);
extern void *FUN_02030dd0(void *);
extern void *FUN_02099ec8(void *, void *, int);
extern void *FUN_020306e4(void *, void *, int, u32);
extern void  FUN_020304d8(void *);
extern void *FUN_020926d0(void *, void *, u16, u32, u32, u32);
extern void  FUN_02092700(void *, ObjParams2700);
extern void  FUN_0209a478(void *, int);
extern void  FUN_02044c08(void *, const void *, int);
extern void  FUN_0209a33c(void *, u32);
extern void *FUN_02036848(void *, const void *);
extern void *FUN_02030540(void *);
extern void *FUN_020308b0(void *, int);
extern void *FUN_020926b8(void *);
extern void *FUN_0200c2dc(u32, u32, u32, void (*)(void *));

static void obj_0209362c_ctor(void *p) {
    *(u32 *)p = 0u;
}

static void FUN_02093524(u8 *self, u32 count) {
    u16 *ctr = (u16 *)(g_arm9_mem + (0x0211a5b8u - 0x02000000u));
    *ctr = (u16)(*ctr + count);
    u8 base_id = (u8)(*ctr);
    u8 *arr = (u8 *)FUN_0200c2dc(count, 32u, 0u, obj_0209362c_ctor);
    *(u8 **)(self + 412) = arr;
    if (!arr) return;
    s32 px = *(s32 *)(self + 28);
    s32 py = *(s32 *)(self + 32) + 0x1333;
    s32 pz = *(s32 *)(self + 36);
    u16 rot = *(u16 *)(self + 44);
    u8 *prm = *(u8 **)(self + 72);
    s8 p41 = prm ? *(s8 *)(prm + 41) : 0;
    u32 i;
    for (i = 0; i < count; i++) {
        u8 *ent = arr + i * 32u;
        *(s32 *)(ent + 12) = px;
        *(s32 *)(ent + 16) = py;
        *(s32 *)(ent + 20) = pz;
        *(u16 *)(ent + 24) = rot;
        ent[26] = 0u;
        ent[27] = 0u;
        ent[28] = 17u;
        ent[29] = 4u;
        ent[30] = (u8)(base_id - (u8)i);
        *(void **)(ent + 8) = ent + 4;
        ent[4] = (u8)p41;
        void *child = FUN_020926b8(ent + 8);
        *(void **)(ent + 0) = child;
        if (child) {
            void (**vt)(void *) = *(void (***)(void *))child;
            if (vt && vt[1]) vt[1](child);
        }
    }
}

void *FUN_02092b40(u8 *self, void *arg) {
    FUN_0203020c(self, arg, 15);
    FUN_0209a3d4(self + 48, FUN_0203068c(self));
    *(void **)(self + 0)  = g_arm9_mem + (0x020fafe0u - 0x02000000u);
    *(void **)(self + 48) = g_arm9_mem + (0x020fb010u - 0x02000000u);
    u8 *prm = **(u8 ***)(self + 4);
    *(u8 **)(self + 72) = prm;
    *(void **)(self + 76) = FUN_02030dd0(self);
    *(u32 *)(self + 80) = 0u;
    *(u32 *)(self + 84) = 120u;
    *(u32 *)(self + 88) = 0u;
    self[92] = 1u;
    self[93] = 0u;
    *(u32 *)(self + 96) = 0u;
    *(s32 *)(self + 100) = *(s32 *)(self + 32);
    *(u32 *)(self + 104) = 0u;
    *(u32 *)(self + 108) = 0u;
    *(u32 *)(self + 112) = 0u;
    {
        ObjVec3 pos = *(ObjVec3 *)(self + 28);
        FUN_02099ec8(self + 116, &pos, (int)*(u16 *)(self + 44));
    }
    FUN_020306e4(self + 332, prm + 16, 1, 1u);
    FUN_020306e4(self + 340, prm + 24, 1, 0u);
    FUN_020306e4(self + 348, prm + 0,  1, 1u);
    FUN_020306e4(self + 356, prm + 8,  1, 1u);
    FUN_020306e4(self + 364, prm + 32, 1, 0u);
    *(u32 *)(self + 372) = 0u;
    *(s32 *)(self + 376) = -1;
    *(ObjVec3 *)(self + 380) = *(const ObjVec3 *)DAT_020fc958;
    *(ObjVec3 *)(self + 392) = *(const ObjVec3 *)DAT_020fc958;
    *(u16 *)(self + 404) = 0u;
    *(u16 *)(self + 406) = 0u;
    *(u16 *)(self + 408) = 3u;
    *(u32 *)(self + 412) = 0u;
    *(u32 *)(self + 80) = 10u;
    FUN_02093524(self, 3u);
    self[92] = (u8)*(s8 *)(prm + 42);
    *(u16 *)(self + 408) = (u16)(s16)*(s8 *)(prm + 40);
    *(u16 *)(self + 60) = 0u;
    *(u16 *)(self + 62) = 19u;
    if (*(s8 *)(*(u8 **)(self + 4) + 18) == 1) {
        FUN_020304d8(self);
        *(u32 *)(self + 104) = 0x1614u;
    } else {
        ObjVec3 pos = *(ObjVec3 *)(self + 28);
        ObjParams2700 p;
        FUN_020926d0(&p, &pos, *(u16 *)(self + 44), FUN_0203068c(self), 11u, 2u);
        p.d = 12;
        FUN_02092700(self + 116, p);
        FUN_0209a478(self + 48, (int)*(s8 *)(prm + 41) * 3);
        FUN_02044c08(self + 116, g_arm9_mem + (0x020fafccu - 0x02000000u), 0);
        FUN_0209a33c(self + 116, FUN_0203068c(self));
        *(u32 *)(self + 104) = 0x12e1u;
        {
            u8 *flag = *(u8 **)(self + 76);
            if (flag && (*flag & 2u)) *(u32 *)(self + 108) |= 2u;
        }
    }
    return self;
}

void *FUN_020a3b68(u8 *self, void *arg) {
    FUN_0203020c(self, arg, 31);
    FUN_0209a3d4(self + 48, FUN_0203068c(self));
    *(void **)(self + 0)  = g_arm9_mem + (0x020fbf6cu - 0x02000000u);
    *(void **)(self + 48) = g_arm9_mem + (0x020fbf9cu - 0x02000000u);
    u8 *prm = **(u8 ***)(self + 4);
    *(u8 **)(self + 72) = prm;
    {
        ObjVec3 pos = *(ObjVec3 *)(self + 28);
        FUN_02099ec8(self + 76, &pos, (int)*(u16 *)(self + 44));
    }
    FUN_020306e4(self + 292, prm + 24, 1, 1u);
    FUN_020306e4(self + 300, prm + 32, 1, 0u);
    FUN_020306e4(self + 308, prm + 8,  0, 0u);
    FUN_020306e4(self + 316, prm + 16, 1, 0u);
    FUN_020306e4(self + 324, prm + 0,  1, 1u);
    *(ObjVec3 *)(self + 332) = *(const ObjVec3 *)DAT_020fc958;
    *(ObjVec3 *)(self + 344) = *(const ObjVec3 *)DAT_020fc958;
    *(u16 *)(self + 356) = 0u;
    *(u16 *)(self + 358) = 0u;
    *(u32 *)(self + 360) = 1u;
    *(u16 *)(self + 364) = 0u;
    *(u32 *)(self + 368) = 30u;
    *(u32 *)(self + 372) = 0u;
    *(u32 *)(self + 376) = 0u;
    *(u32 *)(self + 52) |= 64u;
    *(ObjVec3 *)(self + 332) = *(ObjVec3 *)(self + 28);
    *(u16 *)(self + 356) = *(u16 *)(self + 44);
    *(ObjVec3 *)(self + 344) = *(ObjVec3 *)(self + 28);
    {
        const s16 *sincos = (const s16 *)(g_arm9_mem + (0x020ed83cu - 0x02000000u));
        s32 idx = ((s32)*(u16 *)(self + 356)) >> 4;
        s32 c = (s32)sincos[idx * 2 + 1];
        s32 s = (s32)sincos[idx * 2];
        ObjVec3 delta;
        delta.x = (s32)(((s64)c * (s64)(-0x3000) + 0x800) >> 12);
        delta.y = 0;
        delta.z = (s32)(((s64)s * (s64)(0x3000) + 0x800) >> 12);
        FUN_02036848(self + 344, &delta);
    }
    if (*(s8 *)(prm + 45) != 0) {
        *(s32 *)(self + 360) = -1;
        s32 deg = (s32)*(s16 *)(prm + 42);
        u16 step = (u16)(((s32)(deg << 16)) / 360);
        *(u16 *)(self + 358) = (u16)(*(u16 *)(self + 44) - step);
    } else {
        *(s32 *)(self + 360) = 1;
        *(u16 *)(self + 358) = *(u16 *)(self + 44);
    }
    {
        s8 spd = *(s8 *)(prm + 44);
        if (spd > 2) *(u16 *)(self + 364) = 1456u;
        else if (spd < 2) *(u16 *)(self + 364) = 364u;
        else *(u16 *)(self + 364) = 728u;
    }
    if (*(s8 *)(*(u8 **)(self + 4) + 18) == 1) {
        FUN_020304d8(self);
        ObjVec3 pos = *(ObjVec3 *)(self + 28);
        ObjParams2700 p;
        FUN_020926d0(&p, &pos, *(u16 *)(self + 44), FUN_0203068c(self), 17u, 4u);
        p.d = 18;
        FUN_02092700(self + 76, p);
        FUN_0209a478(self + 48, (int)*(s8 *)(prm + 46));
        void *res = FUN_02030540(self);
        if (res) {
            FUN_02044c08(self + 76, res, 0);
            FUN_0209a33c(self + 76, FUN_0203068c(self));
            *(u32 *)(self + 216) = 20u;
            s8 m = *(s8 *)(prm + 47);
            if (m == 0) FUN_020308b0(self + 308, 0);
            else if (m == 1) FUN_020308b0(self + 308, 1);
        }
    }
    return self;
}
