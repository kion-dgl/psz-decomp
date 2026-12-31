// FUN_overlay_26__02199380 - readable. matched: src/ov026/FUN_overlay_26__02199380.c
/* Enter Reyhound strafe state: rotate target vector +/-45 deg, cache steer/move velocities, start anim 2. */
#define OV_SELF_02199380
#include "psz_ov026.h"

void EnemyRioh_ReyhoundStrafeEnter(EnemyRiohMoveState *state)
{
    EnemyRiohMoveFrame frame;
    void *actor = state->actor;
    EnemyRiohReyhoundAi *ai_ctrl = OV_PTR(EnemyRiohReyhoundAi *, state->ai_ctrl);
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    Math_RotateVecY(&frame.direction, StageActor_RandRange(actor, 2) == 0 ? 0x2000u : 0xe000u);
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, g_EnemyRioh_ReyhoundStrafeSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.step_vel, &frame.direction, g_EnemyRioh_ReyhoundStrafeMoveSpeed);
    state->step_vel = frame.step_vel;
    StageEvent_StartTrack(actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
}
