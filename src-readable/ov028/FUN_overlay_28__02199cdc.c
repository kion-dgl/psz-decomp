// FUN_overlay_28__02199cdc - readable. matched: src/ov028/FUN_overlay_28__02199cdc.c
/* Rotate Frunaked toward target during ranged-breath attack until animation ends. */
#define OV_SELF_02199CDC
#include "psz_ov028.h"

void EnemyParu_FrunakedRangedUpdate(EnemyParuStateBase *state)
{
    EnemyParuVec3 tgt_pos;
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    if (EnemyParu_FrunakedAiGetTargetPos(ai_ctrl, &tgt_pos))
        EnemyParu_FrunakedTurnTowardTarget(actor, &tgt_pos, 20480);
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
