// FUN_overlay_28__02199074 - readable. matched: src/ov028/FUN_overlay_28__02199074.c
/* Return Frunaked to default AI state once idle animation completes. */
#define OV_SELF_02199074
#include "psz_ov028.h"

void EnemyParu_FrunakedIdleUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
