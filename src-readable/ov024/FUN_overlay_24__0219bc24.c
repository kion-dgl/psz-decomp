// FUN_overlay_24__0219bc24 - readable. matched: src/ov024/FUN_overlay_24__0219bc24.c
/* Enter Hyena approach state: angle around a facing target, compute velocities, and play anim 2. */
#define OV_SELF_0219BC24
#include "psz_ov024.h"

void EnemyGurhacia_HyenaApproachState_Enter(EnemyGurhaciaDualVecState *state)
{
    EnemyGurhaciaHyenaAi *ai_ctrl = OV_PTR(EnemyGurhaciaHyenaAi *, state->ai_ctrl);
    void *actor = state->actor;
    int target_id = ai_ctrl->target_id;
    unsigned int flank_angle;
    EnemyGurhaciaVec3 dir, target_fwd, side, turn_vel, move_vel;

    if (!StageActor_GetDeltaToTarget(actor, target_id, &dir)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    flank_angle = 0;
    if (!PartyActor_GetForwardVector(actor, target_id, &target_fwd)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (Arm_VecDotV5(&target_fwd, &dir) < 0) {
        side = dir;
        Math_RotateVecY(&side, ENEMY_GURHACIA_ANGLE_QUARTER);
        if (Arm_VecDotV5(&target_fwd, &side) < 0)
            flank_angle = 5632u;
        else
            flank_angle = 59904u;
    }
    Math_RotateVecY(&dir, flank_angle);
    if (dir.x || dir.y || dir.z)
        StageVec3_NormalizeHw(&dir, &dir);
    CurveVec3_ScaleFx32(&turn_vel, &dir, &g_EnemyGurhacia_HyenaApproachTurnSpeed);
    state->turn_vel = turn_vel;
    CurveVec3_ScaleFx32(&move_vel, &dir, &g_EnemyGurhacia_HyenaApproachMoveSpeed);
    state->move_vel = move_vel;
    StageEvent_StartTrack(actor, 0, 2, ENEMY_GURHACIA_FX_ONE, 0);
}
