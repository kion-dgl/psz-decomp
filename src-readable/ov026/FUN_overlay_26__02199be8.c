// FUN_overlay_26__02199be8 - readable. matched: src/ov026/FUN_overlay_26__02199be8.c
/* Acquire the nearest target handle from the Hildegigas actor's current position. */
#define OV_SELF_02199BE8
#include "psz_ov026.h"

void EnemyRioh_HildegigasAiAcquireTarget(EnemyRiohHildegigasAi *ai_ctrl)
{
    EnemyRiohVec3 position = OV_PTR(EnemyRiohBaseActor *, ai_ctrl->actor)->pos;
    ai_ctrl->target_handle = EnemyAI_FindNearestTarget(ai_ctrl->actor, &position);
}
