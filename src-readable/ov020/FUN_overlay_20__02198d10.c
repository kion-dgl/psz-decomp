// FUN_overlay_20__02198d10 - readable. matched: src/ov020/FUN_overlay_20__02198d10.c
/* Steer Reyburn's actor yaw smoothly toward the horizontal flight velocity vector. */
#define OV_SELF_02198D10
#define OV020_FX_STRUCT_FROM_INT
#include "psz_ov020.h"

void BossReyburn_FlightUpdateYaw(unsigned char *actor) {
    BossReyburnVec3 direction;
    int scaled, gap_scale, absolute;
    BossReyburnFxVal scaled_abs;
    unsigned short current, target, gap, step;
    int forward;
    void *state;

    Fx32_MulInPlace(&OV_S32_AT(OV_VPTR_AT(actor, 0xd4), 0x64), &g_BossReyburn_FlightYawDampFx);
    state = OV_VPTR_AT(actor, 0xd4);
    if ((OV020_IS_NONZERO(!((OV_S32_AT(state, 0) & 1) == 0))) && (OV020_IS_NONZERO(!(VecFx32_LengthV5(&OV020_VEC3_AT(state, 0xc)) <= g_BossReyburn_ZeroFx)))) {
        current = OV_U16_AT(actor, 0x44);
        direction = OV020_VEC3_AT(OV_VPTR_AT(actor, 0xd4), 0xc);
        direction.y = 0;
        G8Vec3_NormalizeInPlace(&direction);
        target = FX_AcosIdx(direction.z);
        if (direction.x < 0)
            target = (unsigned short)(0x10000 - target);
        gap = (unsigned short)(target - current);
        forward = 1;
        if (gap > 0x8000) {
            gap = (unsigned short)(0x10000 - gap);
            forward = 0;
        }
        if (OV020_IS_NONZERO(forward))
            OV_S32_AT(OV_VPTR_AT(actor, 0xd4), 0x64) += OV_S32_AT(OV_VPTR_AT(actor, 0xd4), 0x68);
        else
            OV_S32_AT(OV_VPTR_AT(actor, 0xd4), 0x64) -= OV_S32_AT(OV_VPTR_AT(actor, 0xd4), 0x68);
        state = OV_VPTR_AT(actor, 0xd4);
        Fx32_AbsToDst(&absolute, &OV_S32_AT(state, 0x64));
        if (OV020_IS_NONZERO(!(absolute <= OV_S32_AT(state, 0x6c)))) {
            state = OV_VPTR_AT(actor, 0xd4);
            if (OV020_IS_NONZERO(!(OV_S32_AT(state, 0x64) >= g_BossReyburn_ZeroFx)))
                OV_S32_AT(state, 0x64) = -OV_S32_AT(state, 0x6c);
            else
                OV_S32_AT(state, 0x64) = OV_S32_AT(state, 0x6c);
        }
        scaled = OV_S32_AT(OV_VPTR_AT(actor, 0xd4), 0x64);
        gap_scale = (int)gap >> 3;
        Fx32_MulInPlace(&scaled, &gap_scale);
        Fx32_AbsToDst(&scaled_abs, &scaled);
        step = (unsigned short)((unsigned int)SoftFloat_ToInt(SoftFloat_MulF32(0x43360b60, SoftFloat_FromFx(scaled_abs))) >> 12);
        if (step > gap)
            current = target;
        else if (OV020_IS_NONZERO(forward))
            current += step;
        else
            current -= step;
        OV_U16_AT(actor, 0x44) = current;
    }
}
