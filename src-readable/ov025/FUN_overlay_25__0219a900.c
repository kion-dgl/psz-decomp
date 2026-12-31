// FUN_overlay_25__0219a900 - readable. matched: src/ov025/FUN_overlay_25__0219a900.c
/* Enter the Frog turn state: latch target position, play turn animation, and reset turn delay timer. */
#define OV_SELF_0219A900
#include "psz_ov025.h"

void EnemyOzette_FrogTurnEnter(EnemyOzetteTargetState *state)
{
    if (!EnemyOzette_FrogAiGetTargetPos(state->ai_ctrl, &state->target_pos))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_OZETTE_FX_ONE, 0);
    state->timer = 0;
}
