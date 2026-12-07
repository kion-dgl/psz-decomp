/* Native macOS port implementations for ov020 (Reyburn / Dragon Boss).
 *
 * Implements all 50 Ghidra-missed ov020 vtable / helper functions
 * (36 empty bx-lr slots + 14 non-trivial boss state-machine & packet functions)
 * plus a void-return override for FUN_overlay_20__02198584 so DAT_overlay_20__0219f928[0..2]
 * all match FUN_overlay_20__02198540's void(void*, const s8*) call_indirect type.
 */
typedef unsigned char      u8;
typedef signed char        s8;
typedef unsigned short     u16;
typedef signed short       s16;
typedef unsigned int       u32;
typedef signed int         s32;
typedef signed long long   s64;

extern u8 g_ov020_mem[];
extern u8 g_arm9_mem[];

#define OV20_PTR(addr)  (g_ov020_mem + ((u32)(addr) - 0x02197f80u))
#define OV20_U32(addr)  (*(u32 *)OV20_PTR(addr))
#define OV20_S32(addr)  (*(s32 *)OV20_PTR(addr))
#define ARM9_PTR(addr)  (g_arm9_mem + ((u32)(addr) - 0x02000000u))
#define ARM9_U32(addr)  (*(u32 *)ARM9_PTR(addr))
#define ARM9_S32(addr)  (*(s32 *)ARM9_PTR(addr))

/* ARM9 external callees */
extern void  FUN_020345f0(s32 *, const void *);
extern s32  *FUN_02034680(void *, const void *);
extern void  FUN_020346f8(void *);
extern s32   FUN_02034b8c(const s32 *, s32);
extern void  FUN_02035408(s32 *, s32, s32, s32);
extern void  FUN_02036348(s32 *, const s32 *, const s32 *);
extern void  FUN_02036368(s32 *);
extern void  FUN_02036384(void *, const s32 *);
extern void  FUN_0203647c(s32 *, const s32 *, const s32 *);
extern void *FUN_02036848(s32 *, const s32 *);
extern s32   FUN_02036c34(void *);
extern void *FUN_02036c88(void *, s32);
extern void  FUN_02037924(void *);
extern void  FUN_02040744(void *);
extern void  FUN_02040c0c(void *, s32, s32, s32, s32);
extern s32   FUN_02040ce8(void *, u32, u32);
extern void  FUN_02040d0c(void *, u32, u32);
extern s32   FUN_02040d2c(void *, s32);
extern void  FUN_0204260c(void *, u32, s32 *, s32 *);
extern void  FUN_0205abac(s32 *, s32, s32);
extern s32   FUN_0205c86c(const s32 *);
extern void  FUN_0205c8cc(const s32 *, s32 *);
extern u16   FUN_0205cc08(s32);
extern s32   FUN_020710a4(void *, void *);
extern s32   FUN_02072650(void *, s32, s32, s32);
extern void  FUN_02072724(void *, s32);
extern void  FUN_02072750(void *, s32, const s32 *);
extern s32   FUN_02074e9c(void *, s32, s32, s32);
extern u8   *FUN_02075040(void *, s32);
extern void  FUN_02075068(void *, s32);
extern void *FUN_020837e8(void);
extern void  FUN_02083a70(s32 *, s32);
extern void *FUN_02083d30(s32 *, const s32 *, const s32 *);
extern s32   FUN_020866b4(s32, s32 *);
extern void  FUN_0208e67c(void *);
extern void *FUN_02090c20(void);
extern void  FUN_02090f74(s16 *, void *, const s32 *, s32);
extern s32   FUN_02091a7c(void *, const void *, s32);
extern s32   FUN_02091aec(void *);
extern s32   FUN_02091c20(void *, s32 *, const s32 *);
extern void  FUN_02092654(s32 *, const s32 *);
extern void  FUN_020bc5cc(s32 *, const s32 *, const s32 *);
extern void  FUN_020bc610(s32 *, const s32 *, const s32 *);
extern void  FUN_020c1d7c(s32, s32, s32, s32, s32);

/* Existing banked src/ov020/ callees */
extern void  FUN_overlay_20__02198518(void *);
extern void  FUN_overlay_20__021985a8(void *, const void *);
extern u32   FUN_overlay_20__02198f08(void *, s32);
extern u32   FUN_overlay_20__02198f20(void *, s32);
extern s32   FUN_overlay_20__02198f28(void *);
extern s32   FUN_overlay_20__02198f3c(void *);
extern s32   FUN_overlay_20__02199054(void *);
extern void  FUN_overlay_20__021990b0(void *, u32);
extern u32   FUN_overlay_20__021990bc(void *);
extern void  FUN_overlay_20__021990c8(void *, u32);
extern u32   FUN_overlay_20__021990d4(void *);
extern u32   FUN_overlay_20__02199fc4(void *, const void *);
extern s32   FUN_overlay_20__0219a0d4(void *);
extern void  FUN_overlay_20__0219aec4(void *);
extern void  FUN_overlay_20__0219b020(void *);
extern void  FUN_overlay_20__0219b088(void *);
extern void  FUN_overlay_20__0219b378(void *);
extern void  FUN_overlay_20__0219b574(void *);
extern void  FUN_overlay_20__0219c868(void *);
extern void  FUN_overlay_20__0219cac0(void *);
extern void  FUN_overlay_20__0219cb98(void *);

/* Forward declarations */
void  FUN_overlay_20__0219a0b8(u8 *self, s32 val);
void *FUN_overlay_20__0219a0c8(u8 *self, const void *arg);
void  FUN_overlay_20__0219a238(u8 *self);

/* =========================================================================
 * Boss packet action thunks (DAT_overlay_20__0219f928[0..2], all void(void*, void*))
 * ========================================================================= */
void FUN_overlay_20__02198584(void **self, u8 *packet) {
    (void)FUN_overlay_20__0219a0c8((u8 *)self[4], packet + 12);
}

void FUN_overlay_20__02198590(void **self, u8 *packet) {
    FUN_overlay_20__0219a0b8((u8 *)self[4], *(s32 *)(packet + 12));
}

void FUN_overlay_20__0219859c(void **self, u8 *packet) {
    (void)packet;
    FUN_overlay_20__0219a238((u8 *)self[4]);
}

/* 0x0219a0b8: Set target/phase field +192 and reset +32 timer */
void FUN_overlay_20__0219a0b8(u8 *self, s32 val) {
    *(s32 *)(self + 192) = val;
    FUN_0208e67c(self + 32);
}

/* 0x0219a0c8: Forward to subobject +96 */
void *FUN_overlay_20__0219a0c8(u8 *self, const void *arg) {
    return (void *)(unsigned long)FUN_overlay_20__02199fc4(self + 96, arg);
}

/* 0x0219a238: Trigger phase/death state message 12 once */
void FUN_overlay_20__0219a238(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    if (*(u32 *)(owner + 236) & 128u) return;
    FUN_overlay_20__02198518(owner);
    if (!FUN_overlay_20__0219a0d4(self)) return;
    if (*(u32 *)(self + 196) != 0u) return;
    {
        u8 msg[48];
        int i;
        for (i = 0; i < 48; i++) msg[i] = 0u;
        *(u32 *)(msg + 4) = 0xffffffffu;
        msg[0] = 1u;
        msg[1] = 12u;
        FUN_overlay_20__021985a8(owner, msg);
        *(u32 *)(self + 196) = 1u;
    }
}

/* =========================================================================
 * Boss state-machine non-trivial vtable methods
 * ========================================================================= */

/* 0x0219ae6c: Roar / phase sub-state dispatcher */
void FUN_overlay_20__0219ae6c(u8 *self) {
    s32 st = *(s32 *)(self + 16);
    if (st == 0) FUN_overlay_20__0219aec4(self);
    else if (st == 1) FUN_overlay_20__0219b020(self);
    else if (st == 2) FUN_overlay_20__0219b088(self);
}

/* 0x0219b224: Bite / lunge attack update + hitbox position sync */
void FUN_overlay_20__0219b224(u8 *self) {
    s32 st = *(s32 *)(self + 12);
    if (st == 0) FUN_overlay_20__0219b378(self);
    else if (st == 1) FUN_overlay_20__0219b574(self);
    if (*(s32 *)(self + 56) != ARM9_S32(0x020ed0a0u)) {
        u8 *owner = *(u8 **)(self + 4);
        const s16 *sc = (const s16 *)ARM9_PTR(0x020ed83cu);
        s32 idx = ((s32)*(u16 *)(owner + 68) >> 4) * 2;
        s32 ofs[3], pos[3];
        ofs[0] = (s32)sc[idx];
        ofs[1] = 0;
        ofs[2] = (s32)sc[idx + 1];
        FUN_02083a70(ofs, 0x1414);
        FUN_0203647c(pos, (const s32 *)(owner + 56), ofs);
        FUN_02072750(owner, *(s32 *)(self + 56), pos);
    }
}

/* 0x0219bc24: Clear sub-flag +144 on state exit */
void FUN_overlay_20__0219bc24(u8 *self) {
    u8 *ctx = *(u8 **)(self + 8);
    *(u32 *)(ctx + 144) = 0u;
}

/* 0x0219c480: Sweeping fire breath state update */
void FUN_overlay_20__0219c480(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    const s16 *sc = (const s16 *)ARM9_PTR(0x020ed83cu);

    if (*(s32 *)(self + 68) != 0) {
        s32 rem = *(s32 *)(self + 72) - 1;
        *(s32 *)(self + 72) = rem;
        if (rem < 0) {
            FUN_02037924(*(void **)(self + 8));
            return;
        }
        {
            u32 a = FUN_overlay_20__021990bc(owner);
            u32 r;
            if (a > 0x8000u) {
                u32 d = (u16)(0x10000u - a);
                r = (u16)(0x10000u - (u32)(((s32)d * rem) / 30));
            } else {
                r = (u16)(((s32)a * rem) / 30);
            }
            FUN_overlay_20__021990b0(owner, r);
        }
        {
            u32 a = FUN_overlay_20__021990d4(owner);
            u32 r;
            if (a > 0x8000u) {
                u32 d = (u16)(0x10000u - a);
                r = (u16)(0x10000u - (u32)(((s32)d * rem) / 30));
            } else {
                r = (u16)(((s32)a * rem) / 30);
            }
            FUN_overlay_20__021990c8(owner, r);
        }
        return;
    }

    if (FUN_overlay_20__02199054(owner) != 0) {
        s32 step = (FUN_overlay_20__02198f28(owner) >> 12) / 15;
        s32 prog = FUN_overlay_20__02198f3c(owner);
        {
            u16 ang = (u16)((((s64)prog << 15) + 0x800) >> 12);
            s32 cs = (s32)sc[((s32)(ang >> 4) * 2) + 1];
            s32 fac = (4096 - cs) / 2;
            u16 sweep = (u16)((((s64)(step << 16) * (s64)fac) + 0x800) >> 12);
            FUN_overlay_20__021990c8(owner, (u32)sweep);
        }
        if ((*(s32 *)(self + 64) & 1) == 0 && prog > 0x266) {
            FUN_overlay_20__0219cac0(self);
        }
        FUN_overlay_20__0219cb98(self);

        if (prog > 0x59a && prog < 0xd9a) {
            if (*(s32 *)(self + 12) == ARM9_S32(0x020ed09cu)) {
                *(s32 *)(self + 12) = FUN_02074e9c(owner, 4, 1, 0);
            }
            {
                u8 *eff = FUN_02075040(owner, *(s32 *)(self + 12));
                if (eff) {
                    s32 mtx43[12];
                    s32 pos[3];
                    s32 rot33[9];
                    s16 pan_vol[2];
                    int i;
                    void *mdl = FUN_02036c88(owner, 0);
                    FUN_0204260c(mdl, 12u, mtx43, (s32 *)0);
                    FUN_02035408(pos, mtx43[9], mtx43[10], mtx43[11]);
                    *(s32 *)(eff + 92) = pos[0];
                    *(s32 *)(eff + 96) = pos[1];
                    *(s32 *)(eff + 100) = pos[2];
                    {
                        s32 idx = ((s32)*(u16 *)(owner + 68) >> 4) * 2;
                        FUN_0205abac(rot33, (s32)sc[idx], (s32)sc[idx + 1]);
                    }
                    for (i = 0; i < 9; i++) ((s32 *)(eff + 112))[i] = rot33[i];
                    FUN_02090f74(pan_vol, FUN_02090c20(), pos, 1);
                    FUN_020c1d7c(25, 6, (s32)pan_vol[0], (s32)pan_vol[1], 4);
                }
            }
        } else {
            s32 inv = ARM9_S32(0x020ed09cu);
            if (*(s32 *)(self + 12) != inv) {
                FUN_02075068(owner, *(s32 *)(self + 12));
                *(s32 *)(self + 12) = inv;
            }
        }
        if (*(s32 *)(self + 16) == ARM9_S32(0x020ed0a0u)) {
            *(s32 *)(self + 16) = FUN_02072650(owner, 1, 0, 0);
        }
        FUN_02072750(owner, *(s32 *)(self + 16), (const s32 *)(owner + 56));
    } else {
        s32 rem = *(s32 *)(self + 64) - 1;
        *(s32 *)(self + 64) = rem;
        if (rem >= 0) {
            const s32 *zvec = (const s32 *)ARM9_PTR(0x020fc958u);
            s32 v20 = (s32)((((s64)*(s32 *)(self + 20) * (s64)0x119a) + 0x800) >> 12);
            s32 v24 = (s32)((((s64)*(s32 *)(self + 24) * (s64)0x119a) + 0x800) >> 12);
            *(s32 *)(self + 20) = v20;
            *(s32 *)(self + 24) = v24;
            (void)FUN_overlay_20__02198f08(owner, v20);
            (void)FUN_overlay_20__02198f20(owner, v24);
            *(s32 *)(self + 28) = zvec[0];
            *(s32 *)(self + 32) = zvec[1];
            *(s32 *)(self + 36) = zvec[2];
            *(s32 *)(self + 40) = ARM9_S32(0x020fc988u);
            *(s32 *)(self + 44) = OV20_S32(0x0219fc1cu + 8u);
            *(s32 *)(self + 48) = OV20_S32(0x0219fc1cu + 4u);
            FUN_overlay_20__0219c868(self);
        } else {
            FUN_02040c0c(owner, 0, 23, 4096, 0);
            *(s32 *)(self + 68) = 1;
        }
    }
}

/* 0x0219c768: Sweeping fire breath state exit */
void FUN_overlay_20__0219c768(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    FUN_overlay_20__021990b0(owner, 0u);
    FUN_overlay_20__021990c8(owner, 0u);
    FUN_02075068(owner, *(s32 *)(self + 12));
    *(s32 *)(self + 12) = ARM9_S32(0x020ed09cu);
    FUN_02072724(owner, *(s32 *)(self + 16));
    *(s32 *)(self + 16) = ARM9_S32(0x020ed0a0u);
}

/* 0x0219d1b8: Boss state init from ctx+48 */
void FUN_overlay_20__0219d1b8(u8 *self) {
    u8 *p = *(u8 **)(self + 8) + 48;
    *(s32 *)(self + 48) = *(s32 *)(p + 4);
    *(s32 *)(self + 12) = (s32)(s8)p[12];
    *(s32 *)(self + 16) = (s32)(s8)p[13];
    *(s32 *)(self + 20) = 0;
}

/* 0x0219d9f0: Ground chase / turn-around state update */
void FUN_overlay_20__0219d9f0(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx = *(u8 **)(self + 8);
    s32 dt = FUN_02036c34(owner);
    s32 st = *(s32 *)(self + 12);

    if (st == 0) {
        u16 yaw = *(u16 *)(owner + 68);
        s32 target[3];
        if (FUN_020866b4(*(s32 *)(self + 28), target) != 0) {
            const s16 *sc = (const s16 *)ARM9_PTR(0x020ed83cu);
            s32 *opos = (s32 *)(owner + 56);
            s32 diff[3];
            u16 desired, delta, turn_step;
            s32 ccw = 1;

            FUN_02035408(diff, target[0] - opos[0], target[1] - opos[1], target[2] - opos[2]);
            diff[1] = 0;
            if (diff[0] != 0 || diff[1] != 0 || diff[2] != 0) {
                FUN_0205c8cc(diff, diff);
            }
            desired = FUN_0205cc08(diff[2]);
            if (diff[0] < 0) desired = (u16)(0x10000u - (u32)desired);
            delta = (u16)((u32)desired - (u32)yaw);
            if (delta >= 0x8000u) {
                delta = (u16)(0x10000u - (u32)delta);
                ccw = 0;
            }
            turn_step = (u16)((((s64)dt * (s64)0x1c7) + 0x800) >> 12);

            if (!(OV20_U32(0x0219ff7cu) & 1u)) {
                OV20_S32(0x0219fd7cu) = 30 << 10;
                OV20_U32(0x0219ff7cu) |= 1u;
            }
            {
                s32 idx = ((s32)yaw >> 4) * 2;
                s32 probe[3];
                probe[0] = (s32)sc[idx];
                probe[1] = 0;
                probe[2] = (s32)sc[idx + 1];
                FUN_02092654(probe, (const s32 *)OV20_PTR(0x0219fd7cu));
                probe[0] += opos[0];
                probe[1] += opos[1];
                probe[2] += opos[2];
                if (FUN_02034b8c(probe, 256) == 0) {
                    FUN_02040c0c(owner, 0, ccw ? 15 : 14, 4096, 10);
                    *(s32 *)(self + 12) = 1;
                }
            }
            {
                u16 thresh = (u16)((((s64)dt * (s64)0x38e) + 0x800) >> 12);
                if (delta < thresh) {
                    turn_step = (u16)(((s32)turn_step * (s32)delta) / 0x38e);
                }
            }
            yaw = ccw ? (u16)(yaw + turn_step) : (u16)(yaw - turn_step);
            *(u16 *)(owner + 68) = yaw;
            if (delta >= 0x5555u) {
                FUN_02040c0c(owner, 0, ccw ? 15 : 14, 4096, 10);
                *(s32 *)(self + 12) = 1;
            }
            {
                s32 speed_scaled, step_v[3], next_pos[3];
                s32 idx = ((s32)yaw >> 4) * 2;
                FUN_020bc5cc(&speed_scaled, (const s32 *)OV20_PTR(0x0219fd78u), &dt);
                step_v[0] = (s32)sc[idx];
                step_v[1] = 0;
                step_v[2] = (s32)sc[idx + 1];
                FUN_02092654(step_v, &speed_scaled);
                FUN_02035408(next_pos, opos[0] + step_v[0], opos[1] + step_v[1], opos[2] + step_v[2]);
                FUN_02036384(owner, next_pos);
                *(s32 *)(self + 24) += dt;
            }
        }
    } else if (st == 1) {
        if (FUN_02040d2c(owner, 0) != 0) {
            *(u16 *)(owner + 68) = (u16)(*(u16 *)(owner + 68) + 0x8000u);
            FUN_02040c0c(owner, 0, 4, 4096, 0);
            *(s32 *)(self + 12) = 2;
            *(s32 *)(self + 32) = 0;
        }
    } else if (st == 2) {
        s32 c = *(s32 *)(self + 32) + 1;
        *(s32 *)(self + 32) = c;
        if (c > 2) {
            FUN_02040c0c(owner, 0, 6, 4096, 10);
            *(s32 *)(self + 24) = ARM9_S32(0x020fc988u);
            *(s32 *)(self + 12) = 0;
        }
    }

    *(s32 *)(self + 20) += dt;
    if (*(s32 *)(self + 20) >= *(s32 *)(self + 16) && *(s32 *)(self + 12) == 0) {
        FUN_02037924(ctx);
    }
}

/* 0x0219e240: Boss flight/dive prep state enter */
void FUN_overlay_20__0219e240(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx = *(u8 **)(self + 8) + 48;
    *(u32 *)(owner + 236) &= ~2u;
    FUN_02040c0c(owner, 0, 19, 4096, 10);
    *(s32 *)(self + 12) = 0;
    *(s32 *)(self + 16) = 1;
    *(s32 *)(self + 20) = 0;
    *(s32 *)(self + 24) = 0;
    *(s32 *)(self + 28) = *(s32 *)(ctx + 4);
}

/* 0x0219e49c: Boss turn-toward-target state update.
 * Action 5 (tail/claw swipe) leaves command+0x20 (duration) == 0; on real ARM9 DS
 * hardware _s32_div_f(x, 0) returns 0 without trapping, whereas WASM I32_DIV_S traps! */
void FUN_overlay_20__0219e49c(u8 *self) {
    u8 *actor = *(u8 **)(self + 4);
    void *owner = *(void **)(self + 8);
    s32 dt = FUN_02036c34(actor);
    s32 target_pos[3];

    if (FUN_020866b4(*(s32 *)(self + 24), target_pos) != 0) {
        const s16 *sc = (const s16 *)ARM9_PTR(0x020ed83cu);
        const s32 *op = (const s32 *)(actor + 56);
        s32 diff[3];
        u16 cur_angle = *(u16 *)(actor + 68);
        u16 target_angle, gap, step;
        s32 dir = 1;
        s32 denom, idx;

        diff[0] = target_pos[0] - op[0];
        diff[1] = 0;
        diff[2] = target_pos[2] - op[2];
        if (diff[0] != 0 || diff[2] != 0) {
            FUN_0205c8cc(diff, diff);
        }
        target_angle = FUN_0205cc08(diff[2]);
        if (diff[0] < 0) target_angle = (u16)(0x10000u - (u32)target_angle);

        gap = (u16)(target_angle - cur_angle);
        if (gap >= 0x8000u) {
            gap = (u16)(0x10000u - (u32)gap);
            dir = 0;
        }
        step = (u16)(((s64)*(u16 *)(self + 12) * (s64)dt + 0x800) >> 12);
        denom = (*(s32 *)(self + 16)) >> 12;
        if (denom != 0) {
            idx = ((((*(s32 *)(self + 20)) >> 12) << 15) / denom) >> 4;
            idx &= 0xfff;
            step = (u16)(((s64)step * (s64)sc[idx * 2] + 0x800) >> 12);
        } else {
            step = 0u;
        }
        if (step > gap) {
            cur_angle = target_angle;
            FUN_02037924(owner);
        } else if (dir != 0) {
            cur_angle = (u16)(cur_angle + step);
        } else {
            cur_angle = (u16)(cur_angle - step);
        }
        *(u16 *)(actor + 68) = cur_angle;
    }

    *(s32 *)(self + 20) += dt;
    if (*(s32 *)(self + 20) >= *(s32 *)(self + 16)) {
        FUN_02037924(owner);
    }
}

/* 0x0219e8bc: Boss flight landing / glide-to-point state enter */
void FUN_overlay_20__0219e8bc(u8 *self) {
    u8 *owner = *(u8 **)(self + 4);
    u8 *ctx = *(u8 **)(self + 8) + 48;
    s32 *opos = (s32 *)(owner + 56);
    s32 diff[3], dir[3];
    u16 da;

    FUN_02035408(diff, *(s32 *)(ctx + 36) - opos[0], -opos[1], *(s32 *)(ctx + 40) - opos[2]);
    *(u16 *)(self + 48) = 0u;
    *(s32 *)(self + 16) = opos[0];
    *(s32 *)(self + 20) = opos[1];
    *(s32 *)(self + 24) = opos[2];
    dir[0] = diff[0];
    dir[1] = diff[1];
    dir[2] = diff[2];
    if (dir[0] != 0 || dir[1] != 0 || dir[2] != 0) {
        FUN_0205c8cc(dir, dir);
    }
    *(s32 *)(self + 28) = dir[0];
    *(s32 *)(self + 32) = dir[1];
    *(s32 *)(self + 36) = dir[2];
    *(s32 *)(self + 60) = FUN_0205c86c(diff);
    *(s32 *)(self + 56) = 3 << 12;
    *(s32 *)(self + 64) = 0;
    *(s32 *)(self + 52) = 75;

    da = (u16)(*(u16 *)(ctx + 44) - *(u16 *)(owner + 68));
    *(s32 *)(self + 44) = 1;
    if (da >= 0x8000u) {
        da = (u16)(0x10000u - (u32)da);
        *(s32 *)(self + 44) = 0;
    }
    *(u16 *)(self + 40) = (u16)((s32)(u32)da / *(s32 *)(self + 52));
    *(u32 *)(owner + 236) &= ~1u;
    FUN_02040c0c(owner, 0, 7, 4096, 10);
    *(s32 *)(self + 12) = 0;
}

/* =========================================================================
 * 36 empty (bx lr) ov020 vtable slots + 2 empty __construct_new_array ctors
 * ========================================================================= */
void FUN_overlay_20__0219a9f4(void *p) { (void)p; }
void FUN_overlay_20__0219a9f8(void *p) { (void)p; }
void FUN_overlay_20__0219aa34(void *p) { (void)p; }
void FUN_overlay_20__0219aa38(void *p) { (void)p; }
void FUN_overlay_20__0219aad0(void *p) { (void)p; }
void FUN_overlay_20__0219ae34(void *p) { (void)p; }
void FUN_overlay_20__0219ae90(void *p) { (void)p; }
void FUN_overlay_20__0219b1c4(void *p) { (void)p; }
void FUN_overlay_20__0219b1e8(void *p) { (void)p; }
void FUN_overlay_20__0219b1ec(void *p) { (void)p; }
void FUN_overlay_20__0219b1f0(void *p) { (void)p; }
void FUN_overlay_20__0219b9e4(void *p) { (void)p; }
void FUN_overlay_20__0219bc30(void *p) { (void)p; }
void FUN_overlay_20__0219bcdc(void *p) { (void)p; }
void FUN_overlay_20__0219cc80(void *p) { (void)p; }
void FUN_overlay_20__0219cd00(void *p) { (void)p; }
void FUN_overlay_20__0219cec4(void *p) { (void)p; }
void FUN_overlay_20__0219d1a4(void *p) { (void)p; }
void FUN_overlay_20__0219d1a8(void *p) { (void)p; }
void FUN_overlay_20__0219d3ec(void *p) { (void)p; }
void FUN_overlay_20__0219d3f0(void *p) { (void)p; }
void FUN_overlay_20__0219d478(void *p) { (void)p; }
void FUN_overlay_20__0219dcb0(void *p) { (void)p; }
void FUN_overlay_20__0219dcb4(void *p) { (void)p; }
void FUN_overlay_20__0219dcf0(void *p) { (void)p; }
void FUN_overlay_20__0219dcf4(void *p) { (void)p; }
void FUN_overlay_20__0219df08(void *p) { (void)p; }
void FUN_overlay_20__0219df0c(void *p) { (void)p; }
void FUN_overlay_20__0219e42c(void *p) { (void)p; }
void FUN_overlay_20__0219e430(void *p) { (void)p; }
void FUN_overlay_20__0219e5dc(void *p) { (void)p; }
void FUN_overlay_20__0219e5e0(void *p) { (void)p; }
void FUN_overlay_20__0219eb70(void *p) { (void)p; }
void FUN_overlay_20__0219eb74(void *p) { (void)p; }
void FUN_overlay_20__0219ed14(void *p) { (void)p; }
void FUN_overlay_20__0219ed18(void *p) { (void)p; }

/* =========================================================================
 * Cross-overlay ov020 boss-camera query helpers (called from ARM9 FUN_020836bc)
 * ========================================================================= */

/* ov020 0x0219a81c: Classify Reyburn boss AI camera state (0..3) */
s32 FUN_overlay_20__0219a81c(u8 *ai) {
    s8 act = *(s8 *)(ai + 49);
    if (act == 0) return 0;
    if (act == 1) return 1;
    if (*(void **)(ai + 216) == *(void **)(ai + 8)) {
        u8 *owner = *(u8 **)(ai + 4);
        u32 fl = *(u32 *)(owner + 236);
        if ((fl & 16u) == 0u && (fl & 32u) == 0u) {
            return 2;
        }
    }
    return 3;
}

/* ov020 0x02198340: Return camera state index from boss->ai (+16), or -1 */
s32 FUN_02198340(u8 *boss) {
    u8 *ai = *(u8 **)(boss + 16);
    if (!ai) return -1;
    return FUN_overlay_20__0219a81c(ai);
}

/* ov020 0x02198354: Poll & consume camera-shake trigger flag (0x400 / anim bit 3) */
s32 FUN_02198354(u8 *boss) {
    if ((*(u32 *)(boss + 236) & 0x400u) == 0u) {
        if (FUN_02040ce8(boss, 0u, 3u) == 0) {
            return 0;
        }
    }
    *(u32 *)(boss + 236) &= ~0x400u;
    FUN_02040d0c(boss, 0u, 3u);
    return 1;
}

/* =========================================================================
 * Ghidra-missed ARM9 Reyburn boss-camera spline + state-table handlers
 * (DAT_020fa7ac[0].enter = 0x02083864, [0].update = 0x02083904,
 *  DAT_020fa7ac[1].update = 0x02083c08, spline eval = 0x02091bb4)
 * ========================================================================= */

/* ARM9 0x02091bb4: Evaluate spline at normalized t in [0, 0x1000] */
s32 FUN_02091bb4(u8 *spline, s32 *out_vec, const s32 *t_ptr) {
    s32 t = *t_ptr;
    s32 zero = ARM9_S32(0x020fc988u);
    s32 dist;
    if (t < zero || t > 0x1000) return 0;
    if (*(s32 *)(spline + 40) <= zero) return 0;
    FUN_020bc5cc(&dist, (const s32 *)(spline + 40), t_ptr);
    return FUN_02091c20(spline, out_vec, &dist);
}

/* ARM9 0x02083864: DAT_020fa7ac[0].enter — build 5-point intro fly-in spline */
void FUN_02083864(u8 *cam) {
    u8 *s = cam + 176;
    const s32 *zvec = (const s32 *)ARM9_PTR(0x020fc958u);
    const s32 *offs = (const s32 *)ARM9_PTR(0x020fa770u);
    u8 *player = *(u8 **)ARM9_PTR(0x02108d04u);
    s32 base_pos[3];
    s32 pts[5][3];
    int i;

    base_pos[0] = zvec[0];
    base_pos[1] = zvec[1];
    base_pos[2] = zvec[2];
    if (player) {
        FUN_020345f0(base_pos, player + 156);
    }
    for (i = 0; i < 5; i++) {
        FUN_0203647c(pts[i], base_pos, offs + i * 3);
    }
    FUN_02091a7c(s, pts, 5);
    FUN_02091aec(s);
    *(s32 *)(s + 112) = pts[0][0];
    *(s32 *)(s + 116) = pts[0][1];
    *(s32 *)(s + 120) = pts[0][2];
    *(s32 *)(s + 100) = zvec[0];
    *(s32 *)(s + 104) = zvec[1];
    *(s32 *)(s + 108) = zvec[2];
    *(s32 *)(s + 96) = ARM9_S32(0x020fc988u);
}

/* ARM9 0x02083904: DAT_020fa7ac[0].update — advance intro spline & aim at Reyburn */
void FUN_02083904(u8 *cam) {
    u8 *s = cam + 176;
    u8 *boss = (u8 *)FUN_020837e8();
    s32 dt = boss ? FUN_02036c34(boss) : 0x1000;
    s32 t_step;
    s32 total_len = *(s32 *)(s + 40);
    s32 tmp1, tmp2, max_spd;
    s32 c6 = 6 << 10;
    s32 t;

    FUN_02083a70((s32 *)(s + 100), ARM9_S32(0x020fa750u + 20u));
    FUN_020bc5cc(&t_step, (const s32 *)ARM9_PTR(0x020fa768u), &dt);
    FUN_020bc5cc(&tmp1, &dt, &total_len);
    FUN_020bc610(&tmp2, &tmp1, (const s32 *)ARM9_PTR(0x020fa76cu));
    FUN_020bc5cc(&max_spd, &tmp2, &c6);

    t = *(s32 *)(s + 96) + t_step;
    *(s32 *)(s + 96) = t;
    if (t < 0x1000) {
        s32 tp[3], d[3];
        FUN_02091bb4(s, tp, (const s32 *)(s + 96));
        FUN_02036348(d, tp, (const s32 *)(s + 112));
        FUN_02036368(d);
        FUN_02083a70(d, t_step);
        FUN_02036848((s32 *)(s + 100), d);
        if (FUN_0205c86c((const s32 *)(s + 100)) > max_spd) {
            FUN_02036368((s32 *)(s + 100));
            FUN_02083a70((s32 *)(s + 100), max_spd);
        }
        FUN_02036848((s32 *)(s + 112), (const s32 *)(s + 100));
    }

    if (boss) {
        const s16 *sc = (const s16 *)ARM9_PTR(0x020ed83cu);
        s32 idx = ((s32)*(u16 *)(boss + 68) >> 4) * 2;
        s32 fwd[3];
        s32 look[3];
        fwd[0] = (s32)sc[idx];
        fwd[1] = 0;
        fwd[2] = (s32)sc[idx + 1];
        FUN_02083a70(fwd, 13 << 10);
        fwd[1] = 10 << 10;
        FUN_0203647c(look, (const s32 *)(boss + 56), fwd);
        *(s32 *)(s + 124) = look[0];
        *(s32 *)(s + 128) = look[1];
        *(s32 *)(s + 132) = look[2];
        FUN_02034680(cam + 24, s + 112);
        FUN_02034680(cam + 36, s + 124);
        FUN_020710a4(cam, cam + 36);
        FUN_020346f8(cam);
        FUN_02040744(cam);
    }
}

/* ARM9 0x02083c08: DAT_020fa7ac[1].update — sine-eased transition into boss combat framing */
void FUN_02083c08(u8 *cam) {
    u8 *s = cam + 312;
    u32 *g = (u32 *)ARM9_PTR(0x0211a4ecu);
    const s16 *sc = (const s16 *)ARM9_PTR(0x020ed83cu);
    s32 t, w1, w0;
    u16 ang;
    s32 a[3], b[3], pos[3];
    s32 c[3], d[3], look[3];

    if (!FUN_020837e8()) return;

    if ((g[3] & 1u) == 0u) {
        ARM9_S32(0x020fa750u + 16u) = 0x43800;
        g[3] |= 1u;
    }
    if ((g[2] & 1u) == 0u) {
        s32 one = 0x1000;
        FUN_020bc610((s32 *)ARM9_PTR(0x020fa75cu), &one, (const s32 *)ARM9_PTR(0x020fa760u));
        g[2] |= 1u;
    }

    t = *(s32 *)(s + 0) + ARM9_S32(0x020fa750u + 12u);
    if (t > 0x1000) t = 0x1000;
    *(s32 *)(s + 0) = t;

    ang = (u16)((((s64)t << 14) + 0x800) >> 12);
    w1 = (s32)sc[((s32)(ang >> 4)) * 2];
    w0 = 0x1000 - w1;

    FUN_02083d30(a, &w1, (const s32 *)(s + 28));
    FUN_02083d30(b, &w0, (const s32 *)(s + 4));
    FUN_0203647c(pos, a, b);

    FUN_02083d30(c, &w1, (const s32 *)(s + 40));
    FUN_02083d30(d, &w0, (const s32 *)(s + 16));
    FUN_0203647c(look, c, d);

    FUN_02034680(cam + 24, pos);
    FUN_02034680(cam + 36, look);
    FUN_020710a4(cam, cam + 36);
    FUN_020346f8(cam);
    FUN_02040744(cam);
}
