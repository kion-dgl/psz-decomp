// FUN_overlay_29__0219b564 - readable. matched: src/ov029/FUN_overlay_29__0219b564.c
/* Return Arkzein AI to default state once the rear attack finishes. */
#define OV_SELF_0219B564
#include "psz_ov029.h"

void EnemyArca_ArkzeinRearAttackUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
