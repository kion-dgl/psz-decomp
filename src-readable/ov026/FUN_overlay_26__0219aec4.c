// FUN_overlay_26__0219aec4 - readable. matched: src/ov026/FUN_overlay_26__0219aec4.c
/* Return the Stagg flinch AI controller to default state once the animation finishes. */
#define OV_SELF_0219AEC4
#include "psz_ov026.h"

void EnemyRioh_StaggFlinchUpdate(EnemyRiohStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
