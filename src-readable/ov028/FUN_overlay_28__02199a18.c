// FUN_overlay_28__02199a18 - readable. matched: src/ov028/FUN_overlay_28__02199a18.c
/* Return Frunaked to default AI state once spawn animation completes. */
#define OV_SELF_02199A18
#include "psz_ov028.h"

void EnemyParu_FrunakedSpawnUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
