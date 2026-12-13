// FUN_overlay_25__021984d0 - readable. matched: src/ov025/FUN_overlay_25__021984d0.c
/* Compute the shortest unsigned yaw angle difference between the Roc heading and a direction vector. */
#define OV_SELF_021984D0
#define OV025_ARM_ACOS
#include "psz_ov025.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyOzette_RocCalcHeadingDiff(EnemyOzetteRocActor *actor, const EnemyOzetteVec3Cpp *direction)
{
    unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(*direction).z_val());
    if (Vec3Fx_CopyNormalize(*direction).x_val() < 0)
        heading = ENEMY_OZETTE_ANGLE_FULL - heading;
    unsigned short angle_diff = heading - actor->yaw;
    if (angle_diff >= ENEMY_OZETTE_ANGLE_HALF)
        angle_diff = ENEMY_OZETTE_ANGLE_FULL - angle_diff;
    return angle_diff;
}

#ifdef __cplusplus
}
#endif
