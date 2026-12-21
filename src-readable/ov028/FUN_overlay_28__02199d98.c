// FUN_overlay_28__02199d98 - readable. matched: src/ov028/FUN_overlay_28__02199d98.c
/* Advance Frunaked charge-attack through windup, aim-hold, and strike finish phases. */
#define OV_SELF_02199D98
#include "psz_ov028.h"

void EnemyParu_FrunakedChargeUpdate(EnemyParuFrunakedChargeState *state)
{
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    EnemyParuVec3 tgt_pos;

    if (StageEvent_IsTrackEmpty(actor, 0)) {
        switch (state->phase) {
        case 0:
            StageEvent_StartTrack(actor, 0, 5, ENEMY_PARU_FX_ONE, 0);
            state->phase = 1;
            break;
        case 2:
            StageStateMachine_QueueDefault(state->ai_ctrl);
            break;
        }
    }
    if (state->phase == 1) {
        if (EnemyParu_FrunakedAiGetTargetPos(ai_ctrl, &tgt_pos))
            EnemyParu_FrunakedTurnTowardTarget(actor, &tgt_pos, 0x5000);
        if (state->elapsed > state->hold_limit) {
            if (state->variant == 0)
                StageEvent_StartTrack(actor, 0, 6, ENEMY_PARU_FX_ONE, 0);
            else
                StageEvent_StartTrack(actor, 0, 7, ENEMY_PARU_FX_ONE, 0);
            state->phase = 2;
        }
        state->elapsed += G8EnemyActor_GetSpeed(actor);
    }
}
