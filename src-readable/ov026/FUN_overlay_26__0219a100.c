// FUN_overlay_26__0219a100 - readable. matched: src/ov026/FUN_overlay_26__0219a100.c
/* Count completed Hildegigas idle animation cycles and return to default state when limit is exceeded. */
#define OV_SELF_0219A100
#include "psz_ov026.h"

void EnemyRioh_HildegigasIdleUpdate(EnemyRiohCountState *state)
{
    if (StageEvent_IsTrackComplete(state->actor, 0)) {
        state->count++;
        if (state->count > state->limit)
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
