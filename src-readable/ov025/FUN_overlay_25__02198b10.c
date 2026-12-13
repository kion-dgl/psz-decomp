// FUN_overlay_25__02198b10 - readable. matched: src/ov025/FUN_overlay_25__02198b10.c
/* Update the Seal idle state: turn toward target until wait timer expires. */
#define OV_SELF_02198B10
#include "psz_ov025.h"

void EnemyOzette_SealIdleUpdate(EnemyOzetteTimedState *state)
{
    EnemyOzetteVec3 target_pos;
    void *ai_ctrl = state->ai_ctrl;
    void *actor = state->actor;

    if (EnemyOzette_SealAiGetTargetPos(ai_ctrl, &target_pos))
        EnemyOzette_SealTurnToward(actor, &target_pos);
    if (state->extra > state->timer)
        StageStateMachine_QueueDefault(ai_ctrl);
    state->extra += G8EnemyActor_GetSpeed(actor);
}
