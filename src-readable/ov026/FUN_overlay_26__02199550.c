// FUN_overlay_26__02199550 - readable. matched: src/ov026/FUN_overlay_26__02199550.c
/* Return the Reyhound flinch AI controller to default state once the animation finishes. */
#define OV_SELF_02199550
#include "psz_ov026.h"

void EnemyRioh_ReyhoundFlinchUpdate(EnemyRiohStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
