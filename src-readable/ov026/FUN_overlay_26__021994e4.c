// FUN_overlay_26__021994e4 - readable. matched: src/ov026/FUN_overlay_26__021994e4.c
/* Update Reyhound lunge state: steer, step when lunge bit 1 is active, and finish when anim ends. */
#define OV_SELF_021994E4
#include "psz_ov026.h"

void EnemyRioh_ReyhoundLungeUpdate(EnemyRiohMoveState *state)
{
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    EnemyRioh_ReyhoundSteerMove(actor, &state->steer_vel);
    if (EnemyRioh_ReyhoundHasEventBit1(actor) == 1)
        EnemyRioh_ReyhoundStepMove(actor, &state->step_vel);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
}
