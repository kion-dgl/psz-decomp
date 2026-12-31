// FUN_overlay_25__0219a724 - readable. matched: src/ov025/FUN_overlay_25__0219a724.c
/* Return the Frog AI controller to default state once the flinch animation ends. */
#define OV_SELF_0219A724
#include "psz_ov025.h"

void EnemyOzette_FrogFlinchUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
