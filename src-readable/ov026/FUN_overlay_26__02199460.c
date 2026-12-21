// FUN_overlay_26__02199460 - readable. matched: src/ov026/FUN_overlay_26__02199460.c
/* Enter Reyhound lunge state: normalize target delta, cache steer/move velocities, and start anim 5. */
#define OV_SELF_02199460
#include "psz_ov026.h"

void EnemyRioh_ReyhoundLungeEnter(EnemyRiohMoveState *state)
{
    EnemyRiohMoveFrame frame;
    EnemyRiohReyhoundAi *ai_ctrl = OV_PTR(EnemyRiohReyhoundAi *, state->ai_ctrl);
    void *actor = state->actor;
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, g_EnemyRioh_ReyhoundLungeSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.step_vel, &frame.direction, g_EnemyRioh_ReyhoundLungeMoveSpeed);
    state->step_vel = frame.step_vel;
    StageEvent_StartTrack(actor, 0, 5, ENEMY_RIOH_FX_ONE, 0);
}
