// FUN_overlay_25__0219a424 - readable. matched: src/ov025/FUN_overlay_25__0219a424.c
/* Update the Frog spawn state: switch to idle animation and exit to default state once spawn finishes. */
#define OV_SELF_0219A424
#include "psz_ov025.h"

void EnemyOzette_FrogSpawnUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0)) {
        StageEvent_StartTrack(state->actor, 0, 1, ENEMY_OZETTE_FX_ONE, 0);
        StageStateMachine_QueueDefault(state->ai_ctrl);
    }
}
