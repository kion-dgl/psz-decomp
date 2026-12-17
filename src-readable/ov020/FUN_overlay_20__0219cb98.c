// FUN_overlay_20__0219cb98 - readable. matched: src/ov020/FUN_overlay_20__0219cb98.c
/* Compute flyby pitch bias toward the target point and apply it to the flight controller. */
#define OV_SELF_0219CB98
#include "psz_ov020.h"

#ifdef __cplusplus
extern "C" {
#endif

void BossReyburn_AerialFlybyUpdatePitch(char *self) {
    char *owner = *OV_PTR(char **, (self + 4));
    BossReyburnVec3UnionV *ownerPos = (BossReyburnVec3UnionV *)(owner + 56);
    BossReyburnVec3UnionV horizontal;
    BossReyburnVec3UnionV pitchDifference;
    BossReyburnVec3UnionV difference;
    int mag1;
    int mag2;
    G10_Vec3Sub(&difference, ownerPos, (BossReyburnVec3UnionV *)(self + 52));
    horizontal = difference;
    horizontal.y = 0;
    G8Vec3_NormalizeInPlace(&horizontal);
    G10_Vec3Length(&mag1, &horizontal);
    if ((mag1 != g_BossReyburn_ZeroFx) ? 1 : 0) {
        unsigned short angle = FX_AcosIdx(horizontal.z);
        if (horizontal.x < 0)
            angle = (unsigned short)(0x10000 - angle);
        *OV_PTR(unsigned short *, (owner + 68)) = angle;
    }
    G10_Vec3Sub(&pitchDifference, ownerPos, (BossReyburnVec3UnionV *)(self + 52));
    horizontal = OV020_ZERO_VEC3_UNIONV;
    horizontal.y = pitchDifference.y;
    pitchDifference.y = 0;
    horizontal.z = VecFx32_LengthV5(&pitchDifference);
    G8Vec3_NormalizeInPlace(&horizontal);
    G10_Vec3Length(&mag2, &horizontal);
    if ((mag2 != g_BossReyburn_ZeroFx) ? 1 : 0) {
        unsigned short angle = FX_AcosIdx(horizontal.z);
        if (horizontal.y > 0)
            angle = (unsigned short)(0x10000 - angle);
        BossReyburn_FlightSetPitchBias(owner, angle);
    }
    *(BossReyburnVec3UnionV *)(self + 52) = *ownerPos;
}

#ifdef __cplusplus
}
#endif
