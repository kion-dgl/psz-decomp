// FUN_overlay_26__02198d88 - readable. matched: src/ov026/FUN_overlay_26__02198d88.c
/* Scale a steering vector by Reyhound actor speed and steer toward it. */
#define OV_SELF_02198D88
#include "psz_ov026.h"

void EnemyRioh_ReyhoundSteerMove(void *actor, const EnemyRiohVec3 *dir)
{
    int speed = G8EnemyActor_GetSpeed(actor);
    EnemyRiohVec3 scaled;
    CurveVec3_ScaleFx32(&scaled, dir, &speed);
    StageActor_SteerTowardDirV5(actor, &scaled);
}
