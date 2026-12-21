// FUN_overlay_28__0219a988 - readable. matched: src/ov028/FUN_overlay_28__0219a988.c
/* Update Bolix idle state until the wait animation completes or timer expires. */
#define OV_SELF_0219A988
#include "psz_ov028.h"

void EnemyParu_BolixIdleUpdate(EnemyParuBolixIdleState *state)
{
    void *actor = state->actor;
    if (state->wait_anim == 1) {
        if (StageEvent_IsTrackComplete(actor, 0))
            StageStateMachine_QueueDefault(state->ai_ctrl);
    } else if (++state->elapsed > state->duration)
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
