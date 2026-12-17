// FUN_overlay_20__02198a38 - readable. matched: src/ov020/FUN_overlay_20__02198a38.c
/* Compute damped flight wobble, pitch, and banking roll and apply them to model part 0. */
#define OV_SELF_02198A38
#define OV020_WITH_FX_CMP
#include "psz_ov020.h"

void BossReyburn_FlightUpdatePitchRoll(void *self) {
    BossReyburnVec3 wobble, delta, unit;
    int length, scaled, force, scaled2, force2, sine, negative, absolute, neg1, absolute2, neg2;
    unsigned short angle, roll, pitch;
    void *body;
    int clamp;

    if (OV_S32_AT(self, 0xec) & 4) {
        int v = OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50) + OV_S32_AT(g_BossReyburn_FlightParams, 0x30);
        OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50) = v;
        if (OV020_IS_NONZERO(BossReyburn_GtFx(&v, &OV_S32_AT(g_BossReyburn_FlightParams, 0x34))))
            OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50) = OV_S32_AT(g_BossReyburn_FlightParams, 0x34);
    } else {
        int v = OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50) - OV_S32_AT(g_BossReyburn_FlightParams, 0x30);
        OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50) = v;
        if (OV020_IS_NONZERO(BossReyburn_LtFx(&v, &g_BossReyburn_ZeroFx)))
            OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50) = g_BossReyburn_ZeroFx;
    }

    OV_U16_AT(OV_VPTR_AT(self, 0xd4), 0x4c) += 728;
    {
        int wy = g_BossReyburn_SinCosTable[((int)OV_U16_AT(OV_VPTR_AT(self, 0xd4), 0x4c) >> 4) * 2];
        wobble.x = 0;
        wobble.y = wy;
        wobble.z = 0;
    }
    CurveSpline_ScaleVec3InPlace(&wobble, &OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x50));

    Fx32_MulInPlace(&OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x60), &g_BossReyburn_FlightRollDampFx);
    Fx32_MulInPlace(&OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x58), &g_BossReyburn_FlightRollSpringFx);
    Fx32_MulInPlace(&OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x5c), &g_BossReyburn_FlightPitchDampFx);
    Fx32_MulInPlace(&OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x54), &g_BossReyburn_FlightPitchSpringFx);

    G10_Vec3Sub(&delta, &OV020_VEC3_AT(OV_VPTR_AT(self, 0xd4), 0xc), &OV020_VEC3_AT(OV_VPTR_AT(self, 0xd4), 0x18));
    length = VecFx32_LengthV5(&delta);
    unit = delta;
    G8Vec3_NormalizeInPlace(&unit);

    if (OV020_IS_NONZERO(!((OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0) & 2) == 0))) {
        int tmp;
        int *p58;
        angle = FX_AcosIdx(unit.z);
        if (unit.x < 0)
            angle = (unsigned short)(0x10000 - angle);
        angle = (unsigned short)(angle - OV_U16_AT(self, 0x44));
        sine = g_BossReyburn_SinCosTable[((int)angle >> 4) * 2];
        Fx32_MulToDst(&scaled, &length, &sine);
        Fx32_MulToDst(&force, &scaled, &g_BossReyburn_FlightRollGainFx);
        negative = -4096;
        Fx32_MulInPlace(&force, &negative);
        tmp = OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x60) + force;
        OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x60) = tmp;
        body = OV_VPTR_AT(self, 0xd4);
        OV_S32_AT(body, 0x58) += tmp;
        p58 = &OV_S32_AT(body, 0x58);
        Fx32_AbsToDst(&absolute, p58);
        clamp = OV_S32_AT(g_BossReyburn_FlightParams, 0x20);
        if (OV020_IS_NONZERO(!(absolute < clamp))) {
            int *p;
            if (*p58 >= 0)
                p = &g_BossReyburn_FlightRollMaxFx;
            else {
                neg1 = -clamp;
                p = &neg1;
            }
            *p58 = *p;
        }
    }

    body = OV_VPTR_AT(self, 0xd4);
    roll = (unsigned short)(SoftFloat_ToInt(SoftFloat_MulF32(0x43360b60, SoftFloat_FromInt(OV_S32_AT(body, 0x58)))) >> 12);

    if (OV020_IS_NONZERO(!((OV_S32_AT(body, 0) & 4) == 0))) {
        int tmp;
        int *p54;
        scaled2 = delta.y;
        Fx32_MulToDst(&force2, &scaled2, &g_BossReyburn_FlightPitchGainFx);
        tmp = OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x5c) + force2;
        OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x5c) = tmp;
        body = OV_VPTR_AT(self, 0xd4);
        OV_S32_AT(body, 0x54) += tmp;
        p54 = &OV_S32_AT(body, 0x54);
        Fx32_AbsToDst(&absolute2, p54);
        clamp = OV_S32_AT(g_BossReyburn_FlightParams, 0x10);
        if (OV020_IS_NONZERO(!(absolute2 < clamp))) {
            int *p;
            if (*p54 >= 0)
                p = &g_BossReyburn_FlightPitchMaxFx;
            else {
                neg2 = -clamp;
                p = &neg2;
            }
            *p54 = *p;
        }
    }

    pitch = (unsigned short)(SoftFloat_ToInt(SoftFloat_MulF32(0x43360b60, SoftFloat_FromInt(OV_S32_AT(OV_VPTR_AT(self, 0xd4), 0x54)))) >> 12);
    ModelPartList_SetPartOffset(self, 0, &wobble);
    ModelPartList_SetPartRotX(self, 0, (unsigned short)(pitch + OV_U16_AT(OV_VPTR_AT(self, 0xd4), 0x70)));
    ModelPartList_SetPartRotZ(self, 0, (unsigned short)(roll + OV_U16_AT(OV_VPTR_AT(self, 0xd4), 0x72)));
}
