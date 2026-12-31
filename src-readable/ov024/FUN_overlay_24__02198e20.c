// FUN_overlay_24__02198e20 - readable. matched: src/ov024/FUN_overlay_24__02198e20.c
/* Compute the unsigned shortest yaw angle difference between the Snake and a direction vector. */
#define OV_SELF_02198E20
#define OV024_ARM_ACOS
#include "psz_ov024.h"

#ifdef __cplusplus
extern "C" {
#endif

unsigned short EnemyGurhacia_SnakeActor_CalcYawDiff(EnemyGurhaciaActorCommon *actor,
                                                    const EnemyGurhaciaCppVec *dir)
{
    unsigned short heading = FX_AcosIdx(Vec3Fx_CopyNormalize(*dir).z_val());
    if (Vec3Fx_CopyNormalize(*dir).x_val() < 0)
        heading = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - heading);
    unsigned short diff = OV_U16(heading - actor->yaw);
    if (diff >= ENEMY_GURHACIA_ANGLE_HALF)
        diff = OV_U16(ENEMY_GURHACIA_ANGLE_FULL - diff);
    return diff;
}

#ifdef __cplusplus
}
#endif
