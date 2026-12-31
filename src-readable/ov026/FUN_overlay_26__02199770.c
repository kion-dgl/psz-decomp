// FUN_overlay_26__02199770 - readable. matched: src/ov026/FUN_overlay_26__02199770.c
/* Scale a steering vector by Hildegigas actor speed and steer toward it. */
#define OV_SELF_02199770
#include "psz_ov026.h"

void EnemyRioh_HildegigasSteerMove(void *actor, const EnemyRiohVec3 *dir)
{
    int speed = G8EnemyActor_GetSpeed(actor);
    EnemyRiohVec3 scaled;
    CurveVec3_ScaleFx32(&scaled, dir, &speed);
    StageActor_SteerTowardDirV5(actor, &scaled);
}
