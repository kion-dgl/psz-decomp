// FUN_overlay_28__02198f98 - readable. matched: src/ov028/FUN_overlay_28__02198f98.c
/* Enter Pobomma turn-hop state, caching target position and starting track 2. */
#define OV_SELF_02198F98
#include "psz_ov028.h"

void EnemyParu_PobommaTurnHopEnter(EnemyParuPobommaTurnHopState *state)
{
    if (!EnemyParu_PobommaAiGetTargetPos(state->ai_ctrl, &state->target_pos))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_PARU_FX_ONE, 0);
    state->elapsed = 0;
}
