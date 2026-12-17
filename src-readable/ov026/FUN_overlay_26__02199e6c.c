// FUN_overlay_26__02199e6c - readable. matched: src/ov026/FUN_overlay_26__02199e6c.c
/* Return the Hildegigas flinch AI controller to default state once the animation finishes. */
#define OV_SELF_02199E6C
#include "psz_ov026.h"

void EnemyRioh_HildegigasFlinchUpdate(EnemyRiohStateBase *state)
{
    if (StageEvent_IsTrackEnding(state->actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
}
