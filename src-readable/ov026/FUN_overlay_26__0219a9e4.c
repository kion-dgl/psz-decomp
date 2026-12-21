// FUN_overlay_26__0219a9e4 - readable. matched: src/ov026/FUN_overlay_26__0219a9e4.c
/* Acquire the nearest target handle from the Stagg actor's current position. */
#define OV_SELF_0219A9E4
#include "psz_ov026.h"

void EnemyRioh_StaggAiAcquireTarget(EnemyRiohStaggAi *ai_ctrl)
{
    EnemyRiohVec3 position = OV_PTR(EnemyRiohBaseActor *, ai_ctrl->actor)->pos;
    ai_ctrl->target_handle = EnemyAI_FindNearestTarget(ai_ctrl->actor, &position);
}
