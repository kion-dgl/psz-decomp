// FUN_overlay_29__0219b5ac - readable. matched: src/ov029/FUN_overlay_29__0219b5ac.c
/* Return Arkzein AI to default state once the orb attack finishes. */
#define OV_SELF_0219B5AC
#include "psz_ov029.h"

void EnemyArca_ArkzeinOrbShotUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
