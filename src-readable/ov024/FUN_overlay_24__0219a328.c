// FUN_overlay_24__0219a328 - readable. matched: src/ov024/FUN_overlay_24__0219a328.c
/* Steer the Lizard actor toward a direction vector scaled by its frame speed. */
#define OV_SELF_0219A328
#include "psz_ov024.h"

void EnemyGurhacia_LizardActor_SteerScaled(void *actor, const EnemyGurhaciaVec3 *dir)
{
    int speed = G8EnemyActor_GetSpeed(actor);
    EnemyGurhaciaVec3 scaled;
    CurveVec3_ScaleFx32(&scaled, dir, &speed);
    StageActor_SteerTowardDirV5(actor, &scaled);
}
