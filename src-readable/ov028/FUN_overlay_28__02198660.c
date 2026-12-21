// FUN_overlay_28__02198660 - readable. matched: src/ov028/FUN_overlay_28__02198660.c
/* Compute the unsigned shortest yaw angle difference from Pobomma to a direction vector. */
#define OV_SELF_02198660
#include "psz_ov028.h"

unsigned short EnemyParu_PobommaAngleDiffToDir(EnemyParuPobommaActor *actor, const EnemyParuVec3 *dir_vec)
{
    EnemyParuVec3 norm_z = *dir_vec;
    EnemyParuVec3 norm_x;
    unsigned short desired_yaw;
    unsigned short yaw_diff;

    G8Vec3_NormalizeInPlace(&norm_z);
    desired_yaw = FX_AcosIdx(norm_z.z);
    norm_x = *dir_vec;
    G8Vec3_NormalizeInPlace(&norm_x);
    if (norm_x.x < 0)
        desired_yaw = OV_U16(ENEMY_PARU_ANGLE_FULL - desired_yaw);
    yaw_diff = OV_U16(desired_yaw - actor->yaw);
    if (yaw_diff >= ENEMY_PARU_ANGLE_HALF)
        yaw_diff = OV_U16(ENEMY_PARU_ANGLE_FULL - yaw_diff);
    return yaw_diff;
}
