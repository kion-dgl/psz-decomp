// FUN_overlay_26__02199b34 - readable. matched: src/ov026/FUN_overlay_26__02199b34.c
/* Update Hildegigas AI: select punch, leap, chase, or idle based on target vector. */
#define OV_SELF_02199B34
#include "psz_ov026.h"

void EnemyRioh_HildegigasAiUpdate(EnemyRiohHildegigasAi *ai_ctrl)
{
    EnemyRiohVec3 delta;

    if (OV026_IS_FALSE(ai_ctrl->current_state == ai_ctrl->default_state)) {
        if (OV026_IS_FALSE(ai_ctrl->state_chase == ai_ctrl->current_state))
            return;
        if (OV026_IS_ONE(StageActor_RandRange(ai_ctrl->actor, 10) >= 1))
            return;
    }
    if (StageActor_GetDeltaToTarget(ai_ctrl->actor, ai_ctrl->target_handle, &delta) == 1) {
        if (EnemyRioh_HildegigasAiShouldPunch(ai_ctrl, &delta) == 1)
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_punch);
        else if (EnemyRioh_HildegigasAiShouldLeap(ai_ctrl, &delta) == 1)
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_leap);
        else if (OV026_IS_FALSE(ai_ctrl->state_chase == ai_ctrl->current_state))
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_chase);
    } else {
        EnemyRioh_HildegigasAiAcquireTarget(ai_ctrl);
        if (OV026_IS_FALSE(ai_ctrl->state_idle == ai_ctrl->current_state))
            StageStateMachine_QueueNext(ai_ctrl, ai_ctrl->state_idle);
    }
}
