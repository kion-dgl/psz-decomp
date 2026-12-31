// FUN_overlay_26__0219a4f4 - readable. matched: src/ov026/FUN_overlay_26__0219a4f4.c
/* Scale a steering vector by Stagg actor speed and steer toward it. */
#define OV_SELF_0219A4F4
#include "psz_ov026.h"

void EnemyRioh_StaggSteerMove(void *actor, const EnemyRiohVec3 *dir)
{
    int speed = G8EnemyActor_GetSpeed(actor);
    EnemyRiohVec3 scaled;
    CurveVec3_ScaleFx32(&scaled, dir, &speed);
    StageActor_SteerTowardDirV5(actor, &scaled);
}
