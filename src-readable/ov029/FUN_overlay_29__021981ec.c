// FUN_overlay_29__021981ec - readable. matched: src/ov029/FUN_overlay_29__021981ec.c
/* Return Finjer AI to default state once the flinch track finishes. */
#define OV_SELF_021981EC
#include "psz_ov029.h"

void EnemyArca_FinjerFlinchUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
