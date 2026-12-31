// FUN_overlay_26__0219a15c - readable. matched: src/ov026/FUN_overlay_26__0219a15c.c
/* Count completed Reyhound wait animation cycles and return to default state when limit is exceeded. */
#define OV_SELF_0219A15C
#include "psz_ov026.h"

void EnemyRioh_ReyhoundWaitUpdate(EnemyRiohCountState *state)
{
    if (StageEvent_IsTrackComplete(state->actor, 0)) {
        state->count++;
        if (state->count > state->limit)
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
