// FUN_overlay_26__0219915c - readable. matched: src/ov026/FUN_overlay_26__0219915c.c
/* Acquire the nearest target handle from the Reyhound actor's current position. */
#define OV_SELF_0219915C
#include "psz_ov026.h"

void EnemyRioh_ReyhoundAiAcquireTarget(EnemyRiohReyhoundAi *ai_ctrl)
{
    EnemyRiohVec3 position = OV_PTR(EnemyRiohBaseActor *, ai_ctrl->actor)->pos;
    ai_ctrl->target_handle = EnemyAI_FindNearestTarget(ai_ctrl->actor, &position);
}
