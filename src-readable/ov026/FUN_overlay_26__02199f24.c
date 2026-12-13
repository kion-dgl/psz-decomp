// FUN_overlay_26__02199f24 - readable. matched: src/ov026/FUN_overlay_26__02199f24.c
/* Enter Hildegigas rush state: flatten/normalize target delta, cache velocities, and start anim 4. */
#define OV_SELF_02199F24
#include "psz_ov026.h"

void EnemyRioh_HildegigasRushEnter(EnemyRiohChargeState *state)
{
    EnemyRiohHildegigasAi *ai_ctrl = OV_PTR(EnemyRiohHildegigasAi *, state->ai_ctrl);
    void *actor = state->actor;
    EnemyRiohMoveFrame frame;
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    frame.direction.y = 0;
    G8Vec3_NormalizeInPlace(&frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, g_EnemyRioh_HildegigasRushSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.step_vel, &frame.direction, g_EnemyRioh_HildegigasRushMoveSpeed);
    state->step_vel = frame.step_vel;
    StageEvent_StartTrack(actor, 0, 4, ENEMY_RIOH_FX_ONE, 0);
    state->phase = 0;
}
