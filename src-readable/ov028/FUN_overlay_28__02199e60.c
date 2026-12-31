// FUN_overlay_28__02199e60 - readable. matched: src/ov028/FUN_overlay_28__02199e60.c
/* Return Frunaked to default AI state once flinch animation ends. */
#define OV_SELF_02199E60
#include "psz_ov028.h"

void EnemyParu_FrunakedFlinchUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
