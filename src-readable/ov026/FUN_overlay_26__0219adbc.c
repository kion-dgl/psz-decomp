// FUN_overlay_26__0219adbc - readable. matched: src/ov026/FUN_overlay_26__0219adbc.c
/* Enter Stagg attack state: normalize target delta, cache velocities, and start melee or ranged anim. */
#define OV_SELF_0219ADBC
#define OV026_ARM_NORMALIZE
#include "psz_ov026.h"

void EnemyRioh_StaggAttackEnter(EnemyRiohMoveState *state)
{
    EnemyRiohMoveFrame frame;
    EnemyRiohStaggAi *ai_ctrl = OV_PTR(EnemyRiohStaggAi *, state->ai_ctrl);
    void *actor = state->actor;
    if (!StageActor_GetDeltaToTarget(actor, ai_ctrl->target_handle, &frame.direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (frame.direction.x || frame.direction.y || frame.direction.z)
        StageVec3_NormalizeHw(&frame.direction, &frame.direction);
    CurveVec3_ScaleFx32(&frame.steer_vel, &frame.direction, &g_EnemyRioh_StaggAttackSteerSpeed);
    state->steer_vel = frame.steer_vel;
    CurveVec3_ScaleFx32(&frame.step_vel, &frame.direction, &g_EnemyRioh_StaggAttackMoveSpeed);
    state->step_vel = frame.step_vel;
    {
        int anim_id = 5;
        if (ai_ctrl->attack_kind == 1)
            anim_id = 6;
        StageEvent_StartTrack(actor, 0, anim_id, ENEMY_RIOH_FX_ONE, 0);
    }
}
