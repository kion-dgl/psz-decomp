// FUN_overlay_30__02199488 - readable. matched: src/ov030/FUN_overlay_30__02199488.c
/* Update Eulad spawn state: queue default AI state once spawn track ends. */
#define OV_SELF_02199488
#include "psz_ov030.h"

void EnemyShrine_EuladSpawnUpdate(EnemyShrineStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
