// FUN_overlay_26__02198520 - readable. matched: src/ov026/FUN_overlay_26__02198520.c
/* Return the Usanny flinch AI controller to default state once the animation finishes. */
#define OV_SELF_02198520
#include "psz_ov026.h"

void EnemyRioh_UsannyFlinchUpdate(EnemyRiohStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
