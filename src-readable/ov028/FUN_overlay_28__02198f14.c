// FUN_overlay_28__02198f14 - readable. matched: src/ov028/FUN_overlay_28__02198f14.c
/* Enter Pobomma bomb-throw state, caching target position and starting track 4. */
#define OV_SELF_02198F14
#include "psz_ov028.h"

void EnemyParu_PobommaBombThrowEnter(EnemyParuPobommaBombState *state)
{
    if (!EnemyParu_PobommaAiGetTargetPos(state->ai_ctrl, &state->target_pos))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    StageEvent_StartTrack(state->actor, 0, 4, ENEMY_PARU_FX_ONE, 0);
}
