// FUN_overlay_28__0219a860 - readable. matched: src/ov028/FUN_overlay_28__0219a860.c
/* Return Bolix to default AI state once flinch animation ends. */
#define OV_SELF_0219A860
#include "psz_ov028.h"

void EnemyParu_BolixFlinchUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
