// FUN_overlay_29__0219b46c - readable. matched: src/ov029/FUN_overlay_29__0219b46c.c
/* Return Arkzein AI to default state once the spawn track finishes. */
#define OV_SELF_0219B46C
#include "psz_ov029.h"

void EnemyArca_ArkzeinSpawnUpdate(EnemyArcaStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
