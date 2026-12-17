// FUN_overlay_26__02199d14 - readable. matched: src/ov026/FUN_overlay_26__02199d14.c
/* Return Hildegigas AI controller to default state once the spawn animation ends. */
#define OV_SELF_02199D14
#include "psz_ov026.h"

void EnemyRioh_HildegigasSpawnUpdate(EnemyRiohStateBase *state)
{
    void *ai_ctrl = state->ai_ctrl;
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
}
