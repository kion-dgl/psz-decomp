// FUN_overlay_29__02199438 - readable. matched: src/ov029/FUN_overlay_29__02199438.c
/* Steer Korse facing toward a direction vector scaled by actor speed. */
#define OV_SELF_02199438
#include "psz_ov029.h"

void EnemyArca_KorseSteerTowardDir(void *actor, const EnemyArcaVec3 *dir_vec)
{
    int speed_scale = G8EnemyActor_GetSpeed(actor);
    EnemyArcaVec3 scaled_dir;
    CurveVec3_ScaleFx32(&scaled_dir, dir_vec, &speed_scale);
    StageActor_SteerTowardDirV5(actor, &scaled_dir);
}
