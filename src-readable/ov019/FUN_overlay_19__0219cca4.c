// FUN_overlay_19__0219cca4 - readable. matched: src/ov019/FUN_overlay_19__0219cca4.c
/* Return Dark Falz to the default AI state once its idle or roar animation ends. */
#define OV_SELF_0219CCA4
#include "psz_ov019.h"

void BossDarkFalz_IdleStateUpdate(void **state)
{
    if (StageEvent_IsTrackEnding(state[1], 0))
        StageStateMachine_QueueDefault(state[2]);
}
