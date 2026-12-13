// FUN_overlay_28__0219b4f0 - readable. matched: src/ov028/FUN_overlay_28__0219b4f0.c
/* Find and store the nearest target handle for the Izmaela AI. */
#define OV_SELF_0219B4F0
#include "psz_ov028.h"

void EnemyParu_IzmaelaAiFindTarget(EnemyParuIzmaelaAi *ai)
{
    EnemyParuVec3 cur_pos = OV_PTR(EnemyParuIzmaelaActor *, ai->actor)->pos;
    ai->target_handle = EnemyAI_FindNearestTarget(ai->actor, &cur_pos);
}
