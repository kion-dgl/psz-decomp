// FUN_overlay_28__0219b5d4 - readable. matched: src/ov028/FUN_overlay_28__0219b5d4.c
/* Return Izmaela to default AI state once spawn animation ends. */
#define OV_SELF_0219B5D4
#include "psz_ov028.h"

void EnemyParu_IzmaelaSpawnUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
