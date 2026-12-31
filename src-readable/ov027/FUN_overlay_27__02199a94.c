// FUN_overlay_27__02199a94 - readable. matched: src/ov027/FUN_overlay_27__02199a94.c
/* Compute the unsigned heading angle difference between the Mole yaw and a direction vector. */
#define OV_SELF_02199A94
#define OV027_VEC_VAL_API
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyMakara_MoleCalcHeadingDiff(EnemyMakaraActorCpp *actor, const EnemyMakaraVec3Cpp *direction)
{
    unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(*direction).z_val());
    if (Vec3Fx_CopyNormalize(*direction).x_val() < 0)
        heading = ENEMY_MAKARA_ANGLE_FULL - heading;
    unsigned short angle_diff = heading - actor->yaw;
    if (angle_diff >= ENEMY_MAKARA_ANGLE_HALF)
        angle_diff = ENEMY_MAKARA_ANGLE_FULL - angle_diff;
    return angle_diff;
}

#ifdef __cplusplus
}
#endif
