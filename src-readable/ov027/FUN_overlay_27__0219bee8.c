// FUN_overlay_27__0219bee8 - readable. matched: src/ov027/FUN_overlay_27__0219bee8.c
/* Update the Tiger idle state: count animation loops and return to default when done. */
#define OV_SELF_0219BEE8
#include "psz_ov027.h"

void EnemyMakara_TigerIdleUpdate(EnemyMakaraTigerIdleState *state)
{
    if (StageEvent_IsTrackComplete(state->actor, 0)) {
        state->loop_count++;
        if (state->loop_count > state->loop_limit)
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
