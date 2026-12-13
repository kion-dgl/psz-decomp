// FUN_overlay_28__0219ac88 - readable. matched: src/ov028/FUN_overlay_28__0219ac88.c
/* Translate the Izmaela actor along a displacement scaled by its fixed-point speed. */
#define OV_SELF_0219AC88
#include "psz_ov028.h"

void EnemyParu_IzmaelaMoveByDir(EnemyParuIzmaelaActor *actor, const EnemyParuVec3 *move_dir)
{
    int speed_dt;
    EnemyParuVec3 disp;
    EnemyParuVec3 next_pos;
    speed_dt = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&disp, move_dir, &speed_dt);
    G10_Vec3Add(&next_pos, &actor->pos, &disp);
    G8EnemyActor_SetPos(actor, &next_pos);
}
