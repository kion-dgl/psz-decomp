// FUN_overlay_24__0219abd0 - readable. matched: src/ov024/FUN_overlay_24__0219abd0.c
/* Steer the Vulture actor toward a direction vector scaled by its frame speed. */
#define OV_SELF_0219ABD0
#include "psz_ov024.h"

void EnemyGurhacia_VultureActor_SteerScaled(void *actor, const EnemyGurhaciaVec3 *dir)
{
    int speed = G8EnemyActor_GetSpeed(actor);
    EnemyGurhaciaVec3 scaled;
    CurveVec3_ScaleFx32(&scaled, dir, &speed);
    StageActor_SteerTowardDirV5(actor, &scaled);
}
