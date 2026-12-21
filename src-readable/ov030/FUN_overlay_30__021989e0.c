// FUN_overlay_30__021989e0 - readable. matched: src/ov030/FUN_overlay_30__021989e0.c
/* Update Eulad attack state: track target slowly and return to default when cast finishes. */
#define OV_SELF_021989E0
#include "psz_ov030.h"

void EnemyShrine_EuladAttackUpdate(EnemyShrineStateBase *state)
{
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    EnemyShrineActor *actor = state->actor;
    EnemyShrineVec3 target_pos;

    if (EnemyShrine_EuladAiGetTargetPos(ai, &target_pos) == 1)
        EnemyShrine_EuladTurnToward(actor, &target_pos, 384u, 0u);
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        ai->next_action = 0;
        StageStateMachine_QueueDefault(ai);
    }
}
