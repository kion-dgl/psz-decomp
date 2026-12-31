// FUN_overlay_27__0219a270 - readable. matched: src/ov027/FUN_overlay_27__0219a270.c
/* Enter the Mole chase state: fetch target position or fall back to idle. */
#define OV_SELF_0219A270
#include "psz_ov027.h"

void EnemyMakara_MoleChaseEnter(EnemyMakaraMoleChaseState *state)
{
    EnemyMakaraMoleAi *ai = OV_PTR(EnemyMakaraMoleAi *, state->ai_ctrl);
    state->has_target = EnemyMakara_MoleAiGetTargetPos(ai, &state->target_pos);
    if (!state->has_target) {
        ai->next_action = 1;
        StageStateMachine_QueueDefault(state->ai_ctrl);
    }
    state->timer = 0;
    StageEvent_StartTrack(state->actor, 0, 2, ENEMY_MAKARA_FX_ONE, 10);
}
