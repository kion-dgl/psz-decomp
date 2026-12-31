// FUN_overlay_25__0219a838 - readable. matched: src/ov025/FUN_overlay_25__0219a838.c
/* Enter the Frog spit attack state: latch target position and start the spit animation. */
#define OV_SELF_0219A838
#include "psz_ov025.h"

void EnemyOzette_FrogSpitEnter(EnemyOzetteTargetState *state)
{
    if (!EnemyOzette_FrogAiGetTargetPos(state->ai_ctrl, &state->target_pos))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_OZETTE_FX_ONE, 0);
}
