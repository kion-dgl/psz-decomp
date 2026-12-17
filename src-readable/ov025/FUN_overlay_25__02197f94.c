// FUN_overlay_25__02197f94 - readable. matched: src/ov025/FUN_overlay_25__02197f94.c
/* Return the Roc AI controller to default state once the flinch animation ends. */
#define OV_SELF_02197F94
#include "psz_ov025.h"

void EnemyOzette_RocFlinchUpdate(EnemyOzetteStateBase *state)
{
    if (StageEvent_IsTrackEmpty(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
