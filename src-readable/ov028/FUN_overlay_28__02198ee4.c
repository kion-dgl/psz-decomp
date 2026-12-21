// FUN_overlay_28__02198ee4 - readable. matched: src/ov028/FUN_overlay_28__02198ee4.c
/* Return Pobomma to default AI state once melee animation completes. */
#define OV_SELF_02198EE4
#include "psz_ov028.h"

void EnemyParu_PobommaMeleeUpdate(EnemyParuStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
