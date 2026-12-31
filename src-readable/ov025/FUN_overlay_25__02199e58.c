// FUN_overlay_25__02199e58 - readable. matched: src/ov025/FUN_overlay_25__02199e58.c
/* Compute the shortest unsigned yaw angle difference between the Frog heading and a direction vector. */
#define OV_SELF_02199E58
#include "psz_ov025.h"

unsigned short EnemyOzette_FrogCalcHeadingDiff(EnemyOzetteFrogActor *actor, const EnemyOzetteVec3 *direction)
{
    EnemyOzetteVec3 norm_z = *direction;
    EnemyOzetteVec3 norm_x;
    unsigned short heading, angle_diff;

    G8Vec3_NormalizeInPlace(&norm_z);
    heading = FX_AcosIdx(norm_z.z);
    norm_x = *direction;
    G8Vec3_NormalizeInPlace(&norm_x);
    if (norm_x.x < 0)
        heading = OV_U16(ENEMY_OZETTE_ANGLE_FULL - heading);
    angle_diff = OV_U16(heading - actor->yaw);
    if (angle_diff >= ENEMY_OZETTE_ANGLE_HALF)
        angle_diff = OV_U16(ENEMY_OZETTE_ANGLE_FULL - angle_diff);
    return angle_diff;
}
