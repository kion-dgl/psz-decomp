// FUN_overlay_26__0219a194 - readable. matched: src/ov026/FUN_overlay_26__0219a194.c
/* Enter Hildegigas leap state: normalize target delta, cache steer/move velocities, and start anim 6. */
#define OV_SELF_0219A194
#include "psz_ov026.h"

void EnemyRioh_HildegigasLeapEnter(EnemyRiohMoveState *state)
{
    EnemyRiohMoveFrame frame;
    EnemyRiohHildegigasAi *ai_ctrl = OV_PTR(EnemyRiohHildegigasAi *, state->ai_ctrl);
    void *actor = state->actor;
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, g_EnemyRioh_HildegigasLeapSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.step_vel, &frame.direction, g_EnemyRioh_HildegigasLeapMoveSpeed);
    state->step_vel = frame.step_vel;
    StageEvent_StartTrack(actor, 0, 6, ENEMY_RIOH_FX_ONE, 0);
}
