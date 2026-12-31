// FUN_overlay_24__0219b3bc - readable. matched: src/ov024/FUN_overlay_24__0219b3bc.c
/* Enter Hyena strafe state: pick left or right strafe mode and distance tier relative to target. */
#define OV_SELF_0219B3BC
#define OV024_ARM_DOT
#include "psz_ov024.h"

void EnemyGurhacia_HyenaStrafeState_Enter(EnemyGurhaciaTimerState *state)
{
    EnemyGurhaciaHyenaAi *ai_ctrl = OV_PTR(EnemyGurhaciaHyenaAi *, state->ai_ctrl);
    void *actor = state->actor;
    int target_id = ai_ctrl->target_id;
    int side_dot, dist_sq;
    EnemyGurhaciaVec3 dir, target_fwd;
    long long xx, yy, zz;

    if (!StageActor_GetDeltaToTarget(actor, target_id, &dir)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    if (!PartyActor_GetForwardVector(actor, target_id, &target_fwd)) {
        StageStateMachine_QueueDefault(ai_ctrl);
        return;
    }
    Math_RotateVecY(&dir, ENEMY_GURHACIA_ANGLE_QUARTER);
    side_dot = Arm_VecDotV5(&target_fwd, &dir);
    zz = OV_S64(dir.z) * dir.z;
    xx = OV_S64(dir.x) * dir.x;
    yy = OV_S64(dir.y) * dir.y;
    dist_sq = OV_S32(OV_U32((zz + ENEMY_GURHACIA_FX_HALF) >> 12) +
                     (OV_U32((xx + ENEMY_GURHACIA_FX_HALF) >> 12) +
                      OV_U32((yy + ENEMY_GURHACIA_FX_HALF) >> 12)));
    if (side_dot < 0) {
        state->value = OV024_ENUM_BOOL(dist_sq < g_EnemyGurhacia_HyenaStrafeRangeSq) ? 3 : 1;
        StageEvent_StartTrack(actor, 0, 4, ENEMY_GURHACIA_FX_ONE, 0);
    } else {
        state->value = OV024_ENUM_BOOL(dist_sq < g_EnemyGurhacia_HyenaStrafeRangeSq) ? 2 : 0;
        StageEvent_StartTrack(actor, 0, 3, ENEMY_GURHACIA_FX_ONE, 0);
    }
}
