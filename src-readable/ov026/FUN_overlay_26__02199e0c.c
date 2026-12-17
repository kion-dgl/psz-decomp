// FUN_overlay_26__02199e0c - readable. matched: src/ov026/FUN_overlay_26__02199e0c.c
/* Update Hildegigas punch state: steer while bit 1 is active and return to default on anim end. */
#define OV_SELF_02199E0C
#include "psz_ov026.h"

void EnemyRioh_HildegigasPunchUpdate(EnemyRiohTargetState *state)
{
    void *actor = state->actor;
    void *ai_ctrl = state->ai_ctrl;
    if (EnemyRioh_HildegigasHasEventBit1(actor) == 1)
        EnemyRioh_HildegigasSteerMove(actor, &state->target_pos);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
}
