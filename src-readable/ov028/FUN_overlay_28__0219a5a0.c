// FUN_overlay_28__0219a5a0 - readable. matched: src/ov028/FUN_overlay_28__0219a5a0.c
/* Find and store the nearest target handle for the Bolix AI. */
#define OV_SELF_0219A5A0
#include "psz_ov028.h"

void EnemyParu_BolixAiFindTarget(EnemyParuBolixAi *ai)
{
    EnemyParuVec3 cur_pos = OV_PTR(EnemyParuBolixActor *, ai->actor)->pos;
    ai->target_handle = EnemyAI_FindNearestTarget(ai->actor, &cur_pos);
}
