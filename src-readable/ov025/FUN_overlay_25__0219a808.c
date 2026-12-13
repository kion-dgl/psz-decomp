// FUN_overlay_25__0219a808 - readable. matched: src/ov025/FUN_overlay_25__0219a808.c
/* Return the Frog AI controller to default state once the tongue attack animation ends. */
#define OV_SELF_0219A808
#include "psz_ov025.h"

void EnemyOzette_FrogTongueUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
