// FUN_overlay_25__0219a930 - readable. matched: src/ov025/FUN_overlay_25__0219a930.c
/* Update the Frog turn state: rotate toward target after windup delay and exit when animation ends. */
#define OV_SELF_0219A930
#include "psz_ov025.h"

void EnemyOzette_FrogTurnUpdate(EnemyOzetteTargetState *state)
{
    void *actor = state->actor;
    if (state->timer > 10)
        EnemyOzette_FrogTurnToward(actor, &state->target_pos, 61440, 0);
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    state->timer += G8EnemyActor_GetSpeed(actor);
}
