// FUN_overlay_28__02199030 - readable. matched: src/ov028/FUN_overlay_28__02199030.c
/* Return Pobomma to default AI state once forward-hop animation completes. */
#define OV_SELF_02199030
#include "psz_ov028.h"

void EnemyParu_PobommaHopFwdUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
