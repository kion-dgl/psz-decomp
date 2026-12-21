// FUN_overlay_26__021987d4 - readable. matched: src/ov026/FUN_overlay_26__021987d4.c
/* Compute the unsigned angular difference between Usanny yaw and a direction vector. */
#define OV_SELF_021987D4
#include "psz_ov026.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyRioh_UsannyCalcHeadingDiff(EnemyRiohActorCpp *actor, const EnemyRiohVec3Cpp *direction)
{
    unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(*direction).z_val());
    if (Vec3Fx_CopyNormalize(*direction).x_val() < 0)
        heading = ENEMY_RIOH_ANGLE_FULL - heading;
    unsigned short difference = heading - actor->yaw;
    if (difference >= ENEMY_RIOH_ANGLE_HALF)
        difference = ENEMY_RIOH_ANGLE_FULL - difference;
    return difference;
}

#ifdef __cplusplus
}
#endif
