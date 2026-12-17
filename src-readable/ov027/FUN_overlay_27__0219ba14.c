// FUN_overlay_27__0219ba14 - readable. matched: src/ov027/FUN_overlay_27__0219ba14.c
/* Acquire the nearest valid target for the Tiger AI controller. */
#define OV_SELF_0219BA14
#include "psz_ov027.h"

void EnemyMakara_TigerAiFindTarget(EnemyMakaraTigerAi *ai)
{
    EnemyMakaraVec3 origin = OV_PTR(EnemyMakaraActorBase *, ai->actor)->pos;
    ai->target_handle = EnemyAI_FindNearestTarget(ai->actor, &origin);
}
