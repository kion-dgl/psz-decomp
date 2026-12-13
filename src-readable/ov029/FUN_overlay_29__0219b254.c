// FUN_overlay_29__0219b254 - readable. matched: src/ov029/FUN_overlay_29__0219b254.c
/* Acquire the nearest target actor for Arkzein AI. */
#define OV_SELF_0219B254
#include "psz_ov029.h"

void EnemyArca_ArkzeinAiAcquireTarget(EnemyArcaArkzeinAi *ai)
{
    EnemyArcaVec3 origin = OV_PTR(EnemyArcaArkzeinActor *, ai->actor)->pos;
    ai->target_id = EnemyAI_FindNearestTarget(ai->actor, &origin);
}
