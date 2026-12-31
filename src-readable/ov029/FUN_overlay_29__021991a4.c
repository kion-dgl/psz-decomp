// FUN_overlay_29__021991a4 - readable. matched: src/ov029/FUN_overlay_29__021991a4.c
/* Return Finjer AI to default state once the spawn track finishes. */
#define OV_SELF_021991A4
#include "psz_ov029.h"

void EnemyArca_FinjerSpawnUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
