// FUN_overlay_19__0219be64 - readable. matched: src/ov019/FUN_overlay_19__0219be64.c
/* Return Dark Falz to the default AI state once its flinch animation finishes. */
#define OV_SELF_0219BE64
#include "psz_ov019.h"

void BossDarkFalz_FlinchStateUpdate(void **state)
{
    if (StageEvent_IsTrackEnding(state[1], 0))
        StageStateMachine_QueueDefault(state[2]);
}
