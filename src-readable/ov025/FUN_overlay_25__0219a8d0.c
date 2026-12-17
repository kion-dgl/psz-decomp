// FUN_overlay_25__0219a8d0 - readable. matched: src/ov025/FUN_overlay_25__0219a8d0.c
/* Return the Frog AI controller to default state once the hop animation ends. */
#define OV_SELF_0219A8D0
#include "psz_ov025.h"

void EnemyOzette_FrogHopUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
