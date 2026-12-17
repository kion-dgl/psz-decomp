// FUN_overlay_29__0219aad8 - readable. matched: src/ov029/FUN_overlay_29__0219aad8.c
/* Advance Arkzein world position along a direction vector scaled by actor speed. */
#define OV_SELF_0219AAD8
#include "psz_ov029.h"

void EnemyArca_ArkzeinMoveByDir(EnemyArcaArkzeinActor *actor, const EnemyArcaVec3 *move_dir)
{
    int speed_scale = G8EnemyActor_GetSpeed(actor);
    EnemyArcaVec3 scaled_step;
    EnemyArcaVec3 next_pos;
    CurveVec3_ScaleFx32(&scaled_step, move_dir, &speed_scale);
    G10_Vec3Add(&next_pos, &actor->pos, &scaled_step);
    G8EnemyActor_SetPos(actor, &next_pos);
}
