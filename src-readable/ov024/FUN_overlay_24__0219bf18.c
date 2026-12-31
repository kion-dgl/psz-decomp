// FUN_overlay_24__0219bf18 - readable. matched: src/ov024/FUN_overlay_24__0219bf18.c
/* Update Hyena bark state: count completed animation cycles and return to default when done. */
#define OV_SELF_0219BF18
#include "psz_ov024.h"

void EnemyGurhacia_HyenaBarkState_Update(EnemyGurhaciaHyenaBarkState *state)
{
    if (StageEvent_IsTrackComplete(state->actor, 0)) {
        state->loop_count++;
        if (state->loop_count > state->loop_target)
            StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
