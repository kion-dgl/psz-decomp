// FUN_overlay_29__02197fd8 - readable. matched: src/ov029/FUN_overlay_29__02197fd8.c
/* Update Finjer charge state: steer with lead velocity, boost, and brake near target. */
#define OV_SELF_02197FD8
#include "psz_ov029.h"

void EnemyArca_FinjerChargeUpdate(EnemyArcaTimedState *state)
{
    EnemyArcaFinjerActor *actor = OV_PTR(EnemyArcaFinjerActor *, state->actor);
    EnemyArcaFinjerAi *ai = OV_PTR(EnemyArcaFinjerAi *, state->ai_ctrl);
    EnemyArcaVec3 glide_vel, target_pos, forward_dir, actor_pos, delta_pos, lead_target, lead_offset;
    int speed_delta = G8EnemyActor_GetSpeed(actor);
    int speed_sq, min_speed_sq, target_dist_sq, brake_thresh, brake_step;

    glide_vel = actor->glide_vel;
    CurveSpline_ScaleVec3InPlace(&glide_vel, &speed_delta);
    if (EnemyArca_FinjerAiGetTargetPos(ai, &target_pos) == 1) {
        int lead_factor = g_EnemyArca_FinjerChargeParams[4];
        vec3_set(&lead_offset,
            OV029_FX_MUL_I(glide_vel.x, lead_factor),
            OV029_FX_MUL_I(glide_vel.y, lead_factor),
            OV029_FX_MUL_I(glide_vel.z, lead_factor));
        G10_Vec3Sub(&lead_target, &target_pos, &lead_offset);
        EnemyArca_FinjerTurnToward(actor, &lead_target, 0x600u, 0u);
    }
    {
        int sc_idx = OV029_SINCOS_IDX(actor->yaw);
        forward_dir.x = g_EnemyArca_SinCosTable[sc_idx];
        forward_dir.y = 0;
        forward_dir.z = g_EnemyArca_SinCosTable[sc_idx + 1];
    }
    CurveSpline_ScaleVec3InPlace(&forward_dir, &g_EnemyArca_FinjerChargeAccel);
    glide_vel.x += forward_dir.x;
    glide_vel.y += forward_dir.y;
    glide_vel.z += forward_dir.z;
    EnemyArca_FinjerApplyBoost(actor, &g_EnemyArca_FinjerChargeBoostScale, g_EnemyArca_FinjerChargeDurationRef);
    if (OV029_ENUM_BOOL(g_EnemyArca_ZeroFx >= state->timer)) {
        ai->next_action = 2;
        StageStateMachine_QueueDefault(ai);
        return;
    }
    state->timer -= speed_delta;
    actor_pos = actor->pos;
    G10_Vec3Sub(&delta_pos, &target_pos, &actor_pos);
    G10_Vec3Length(&speed_sq, &glide_vel);
    Fx32_MulToDst(&min_speed_sq, &g_EnemyArca_FinjerChargeMinSpeed, &g_EnemyArca_FinjerChargeMinSpeed);
    if (OV029_ENUM_BOOL(speed_sq > min_speed_sq)) {
        Fx32_MulToDst(&brake_step, &speed_sq, &g_EnemyArca_FinjerChargeBrakeScale);
        Fx32_MulToDst(&brake_thresh, &brake_step, &g_EnemyArca_FinjerChargeBrakeScale);
        G10_Vec3Length(&target_dist_sq, &delta_pos);
        if (OV029_ENUM_BOOL(target_dist_sq < brake_thresh)) {
            ai->next_action = 2;
            StageStateMachine_QueueDefault(ai);
        }
    }
}
