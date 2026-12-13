// FUN_overlay_30__02198568 - readable. matched: src/ov030/FUN_overlay_30__02198568.c
/* Compute unsigned angular difference between Eulid facing yaw and a direction vector. */
#define OV_SELF_02198568
#define OV030_ARM_MATH_PRAGMA
#define OV030_VEC3_NORMALIZE_RETVAL
#include "psz_ov030.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyShrine_EulidCalcYawDiff(EnemyShrineActorCpp *actor, const EnemyShrineVec3Cpp *dir_vec)
{
    unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(*dir_vec).z_val());
    if (Vec3Fx_CopyNormalize(*dir_vec).x_val() < 0)
        heading = ENEMY_SHRINE_ANGLE_FULL - heading;
    unsigned short yaw_diff = heading - actor->yaw;
    if (yaw_diff >= ENEMY_SHRINE_ANGLE_HALF)
        yaw_diff = ENEMY_SHRINE_ANGLE_FULL - yaw_diff;
    return yaw_diff;
}

#ifdef __cplusplus
}
#endif
