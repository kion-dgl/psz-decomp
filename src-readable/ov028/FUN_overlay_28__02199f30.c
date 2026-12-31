// FUN_overlay_28__02199f30 - readable. matched: src/ov028/FUN_overlay_28__02199f30.c
/* Rotate Frunaked rapidly toward target during turn-wait until animation finishes. */
#define OV_SELF_02199F30
#include "psz_ov028.h"

void EnemyParu_FrunakedTurnWaitUpdate(EnemyParuStateBase *state)
{
    EnemyParuVec3 tgt_pos;
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    if (EnemyParu_FrunakedAiGetTargetPos(ai_ctrl, &tgt_pos))
        EnemyParu_FrunakedTurnTowardTarget(actor, &tgt_pos, 40960);
    if (StageEvent_IsTrackEmpty(actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
}
