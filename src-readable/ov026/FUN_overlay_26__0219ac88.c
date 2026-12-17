// FUN_overlay_26__0219ac88 - readable. matched: src/ov026/FUN_overlay_26__0219ac88.c
/* Enter Stagg evade state: compute flanking/retreat direction from target facing and start anim 2. */
#define OV_SELF_0219AC88
#include "psz_ov026.h"

void EnemyRioh_StaggEvadeEnter(EnemyRiohMoveState *state)
{
    EnemyRiohStaggAi *ai_ctrl = OV_PTR(EnemyRiohStaggAi *, state->ai_ctrl);
    void *actor = state->actor;
    int target_handle = ai_ctrl->target_handle;
    unsigned int angle = 0;
    EnemyRiohVec3 direction, facing, side;
    EnemyRiohVec3 steer_vel, step_vel;

    if (!StageActor_GetDeltaToTarget(actor, target_handle, &direction)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    angle = 0;
    if (!PartyActor_GetForwardVector(actor, target_handle, &facing)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (Arm_VecDotV5(&facing, &direction) < 0) {
        side = direction;
        Math_RotateVecY(&side, ENEMY_RIOH_ANGLE_QUARTER);
        if (Arm_VecDotV5(&facing, &side) < 0)
            angle = 5632;
        else
            angle = 59904;
    }
    if (ai_ctrl->attacked_flag == 1)
        angle = OV_U16(angle + ENEMY_RIOH_ANGLE_HALF);
    Math_RotateVecY(&direction, angle);
    if (direction.x || direction.y || direction.z)
        StageVec3_NormalizeHw(&direction, &direction);
    CurveVec3_ScaleFx32(&steer_vel, &direction, &g_EnemyRioh_StaggEvadeSteerSpeed);
    state->steer_vel = steer_vel;
    CurveVec3_ScaleFx32(&step_vel, &direction, &g_EnemyRioh_StaggEvadeMoveSpeed);
    state->step_vel = step_vel;
    StageEvent_StartTrack(actor, 0, 2, ENEMY_RIOH_FX_ONE, 0);
}
