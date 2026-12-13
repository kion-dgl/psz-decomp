// FUN_overlay_24__0219b1ec - readable. matched: src/ov024/FUN_overlay_24__0219b1ec.c
/* Enter Vulture wander state: pick a randomized orbit heading and step thresholds around target. */
#define OV_SELF_0219B1EC
#include "psz_ov024.h"

void EnemyGurhacia_VultureWanderState_Enter(EnemyGurhaciaVultureWanderState *state)
{
    EnemyGurhaciaVec3 dir, vel, accel, zero_a, zero_b;
    void *actor = state->actor;
    EnemyGurhaciaVultureAi *ai_ctrl = OV_PTR(EnemyGurhaciaVultureAi *, state->ai_ctrl);
    int dz_sq, dx_sq, dy_sq, is_far, roll;

    if (StageActor_GetDeltaToTarget(actor, ai_ctrl->target_id, &dir) == 1) {
        dz_sq = OV024_FX_SQ(dir.z);
        dx_sq = OV024_FX_SQ(dir.x);
        dy_sq = OV024_FX_SQ(dir.y);
        is_far = OV_BOOL_TEST(OV024_IS_TRUE(dz_sq + (dx_sq + dy_sq) >=
                                            g_EnemyGurhacia_VultureWanderParamsRaw[1]));
        roll = StageActor_RandRange(actor, 3);
        Math_RotateVecY(&dir, g_EnemyGurhacia_VultureWanderAngles[is_far][roll]);
        if (dir.x || dir.y || dir.z)
            StageVec3_NormalizeHw(&dir, &dir);
        CurveVec3_ScaleFx32(&vel, &dir, &g_EnemyGurhacia_VultureWanderMoveSpeed);
        state->move_vel = vel;
        CurveVec3_ScaleFx32(&accel, &dir, &g_EnemyGurhacia_VultureWanderAccelSpeed);
        state->accel_vel = accel;
    } else {
        zero_a.x = 0;
        zero_a.y = 0;
        zero_a.z = 0;
        state->move_vel = zero_a;
        zero_b.x = 0;
        zero_b.y = 0;
        zero_b.z = 0;
        state->accel_vel = zero_b;
    }
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_GURHACIA_FX_ONE, 0);
    state->step_count = 0;
    state->turn_limit = StageActor_RandRange(actor, 2) + 1;
    roll = StageActor_RandRange(actor, 2);
    state->end_limit = state->turn_limit + roll;
}
