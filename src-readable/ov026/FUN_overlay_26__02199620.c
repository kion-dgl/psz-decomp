// FUN_overlay_26__02199620 - readable. matched: src/ov026/FUN_overlay_26__02199620.c
/* Update Hildegigas chase state: advance and steer toward target until animation cycle completes. */
#define OV_SELF_02199620
#include "psz_ov026.h"

void EnemyRioh_HildegigasChaseUpdate(EnemyRiohStateBase *state)
{
    EnemyRiohVec3 direction;
    EnemyRiohVec3 move_vel;
    EnemyRiohVec3 steer_vel;
    void *actor = state->actor;
    EnemyRiohHildegigasAi *ai_ctrl = OV_PTR(EnemyRiohHildegigasAi *, state->ai_ctrl);
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (direction.x || direction.y || direction.z)
        StageVec3_NormalizeHw(&direction, &direction);
    CurveVec3_ScaleFx32(&move_vel, &direction, &g_EnemyRioh_HildegigasChaseMoveSpeed);
    CurveVec3_ScaleFx32(&steer_vel, &direction, &g_EnemyRioh_HildegigasChaseSteerSpeed);
    EnemyRioh_HildegigasStepMove(actor, &move_vel);
    EnemyRioh_HildegigasSteerMove(actor, &steer_vel);
    if (StageEvent_IsTrackComplete(actor, 0))
        StageStateMachine_QueueDefault(ai_ctrl);
}
