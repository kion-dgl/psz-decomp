// FUN_overlay_29__0219b818 - readable. matched: src/ov029/FUN_overlay_29__0219b818.c
/* Return Arkzein AI to default state once the missile track finishes. */
#define OV_SELF_0219B818
#include "psz_ov029.h"

void EnemyArca_ArkzeinMissileUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
