// FUN_overlay_29__021985e4 - readable. matched: src/ov029/FUN_overlay_29__021985e4.c
/* Return Finjer AI to default state once the attack track finishes. */
#define OV_SELF_021985E4
#include "psz_ov029.h"

void EnemyArca_FinjerAttackUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
