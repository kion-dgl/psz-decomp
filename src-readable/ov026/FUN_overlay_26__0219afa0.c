// FUN_overlay_26__0219afa0 - readable. matched: src/ov026/FUN_overlay_26__0219afa0.c
/* Count completed Stagg idle animation cycles and return to default state when limit is exceeded. */
#define OV_SELF_0219AFA0
#include "psz_ov026.h"

void EnemyRioh_StaggIdleUpdate(EnemyRiohCountState *state)
{
    if (StageEvent_IsTrackComplete(state->actor, 0)) {
        state->count++;
        if (state->count > state->limit)
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
