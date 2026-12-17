// FUN_overlay_28__0219a208 - readable. matched: src/ov028/FUN_overlay_28__0219a208.c
/* Steer the Bolix actor toward a direction scaled by its fixed-point speed. */
#define OV_SELF_0219A208
#include "psz_ov028.h"

void EnemyParu_BolixSteerByDir(void *actor, const EnemyParuVec3 *steer_dir)
{
    int speed_dt = G8EnemyActor_GetSpeed(actor);
    EnemyParuVec3 scaled_dir;
    CurveVec3_ScaleFx32(&scaled_dir, steer_dir, &speed_dt);
    StageActor_SteerTowardDirV5(actor, &scaled_dir);
}
