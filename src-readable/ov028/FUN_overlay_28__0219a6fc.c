// FUN_overlay_28__0219a6fc - readable. matched: src/ov028/FUN_overlay_28__0219a6fc.c
/* Advance Bolix uncurl slot 4 animation timer and return to default state when ending. */
#define OV_SELF_0219A6FC
#include "psz_ov028.h"

void EnemyParu_BolixUncurlUpdate(EnemyParuBolixUncurlState *state)
{
    void *actor = state->actor;
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    state->anim_time += G8EnemyActor_GetSpeed(actor);
    StageActor_SetModelSlot(actor, 0, 4, state->anim_time);
}
