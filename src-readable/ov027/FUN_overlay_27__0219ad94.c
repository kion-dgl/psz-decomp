// FUN_overlay_27__0219ad94 - readable. matched: src/ov027/FUN_overlay_27__0219ad94.c
/* Acquire the nearest valid target for the Bat AI controller. */
#define OV_SELF_0219AD94
#include "psz_ov027.h"

void EnemyMakara_BatAiFindTarget(EnemyMakaraBatAi *ai)
{
    EnemyMakaraVec3 origin = OV_PTR(EnemyMakaraActorBase *, ai->actor)->pos;
    ai->target_handle = EnemyAI_FindNearestTarget(ai->actor, &origin);
}
