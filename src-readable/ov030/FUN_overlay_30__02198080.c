// FUN_overlay_30__02198080 - readable. matched: src/ov030/FUN_overlay_30__02198080.c
/* Update Eulid attack state: reset next action and return to default when track finishes. */
#define OV_SELF_02198080
#include "psz_ov030.h"

void EnemyShrine_EulidAttackUpdate(EnemyShrineStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0)) {
        EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
        ai->next_action = 0;
        StageStateMachine_QueueDefault(ai);
    }
}
