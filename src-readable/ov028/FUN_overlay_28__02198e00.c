// FUN_overlay_28__02198e00 - readable. matched: src/ov028/FUN_overlay_28__02198e00.c
/* Return Pobomma to default AI state once flinch animation completes. */
#define OV_SELF_02198E00
#include "psz_ov028.h"

void EnemyParu_PobommaFlinchUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
