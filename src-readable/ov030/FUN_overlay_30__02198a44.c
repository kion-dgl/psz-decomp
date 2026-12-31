// FUN_overlay_30__02198a44 - readable. matched: src/ov030/FUN_overlay_30__02198a44.c
/* Update Eulad flinch state: queue default state when flinch animation ends. */
#define OV_SELF_02198A44
#include "psz_ov030.h"

void EnemyShrine_EuladFlinchUpdate(EnemyShrineStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
