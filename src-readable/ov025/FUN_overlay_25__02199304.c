// FUN_overlay_25__02199304 - readable. matched: src/ov025/FUN_overlay_25__02199304.c
/* Return the Seal AI controller to default state once the spawn animation ends. */
#define OV_SELF_02199304
#include "psz_ov025.h"

void EnemyOzette_SealSpawnUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
