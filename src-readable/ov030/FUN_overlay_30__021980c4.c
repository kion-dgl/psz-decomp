// FUN_overlay_30__021980c4 - readable. matched: src/ov030/FUN_overlay_30__021980c4.c
/* Update Eulid flinch state: queue default state once flinch track completes. */
#define OV_SELF_021980C4
#include "psz_ov030.h"

void EnemyShrine_EulidFlinchUpdate(EnemyShrineStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
