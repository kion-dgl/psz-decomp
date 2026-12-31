// FUN_overlay_28__0219b7b0 - readable. matched: src/ov028/FUN_overlay_28__0219b7b0.c
/* Return Izmaela to default AI state once flinch animation ends. */
#define OV_SELF_0219B7B0
#include "psz_ov028.h"

void EnemyParu_IzmaelaFlinchUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
