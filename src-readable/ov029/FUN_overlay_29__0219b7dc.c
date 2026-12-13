// FUN_overlay_29__0219b7dc - readable. matched: src/ov029/FUN_overlay_29__0219b7dc.c
/* Return Arkzein AI to default state once the charge recovery track is ending. */
#define OV_SELF_0219B7DC
#include "psz_ov029.h"

void EnemyArca_ArkzeinChargeRecover(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
