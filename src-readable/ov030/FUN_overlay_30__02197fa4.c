// FUN_overlay_30__02197fa4 - readable. matched: src/ov030/FUN_overlay_30__02197fa4.c
/* Update Eulid spawn state: queue default AI state once spawn track ends. */
#define OV_SELF_02197FA4
#include "psz_ov030.h"

void EnemyShrine_EulidSpawnUpdate(EnemyShrineStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
