// FUN_overlay_27__0219b138 - readable. matched: src/ov027/FUN_overlay_27__0219b138.c
/* Enter the Bat hover-strafe state: pick angled strafe velocity and flap limits. */
#define OV_SELF_0219B138
#include "psz_ov027.h"

void EnemyMakara_BatHoverEnter(EnemyMakaraBatHoverState *state)
{
    EnemyMakaraVec3 dir, strafe_vel, steer_vel, zero_strafe, zero_steer;
    void *actor = state->actor;
    EnemyMakaraBatAi *ai = OV_PTR(EnemyMakaraBatAi *, state->ai_ctrl);
    int zz, xx, yy, is_far, angle_idx;

    if (StageActor_GetDeltaToTarget(actor, ai->target_handle, &dir) == 1) {
        zz = OV027_FX_MUL_I(dir.z, dir.z);
        xx = OV027_FX_MUL_I(dir.x, dir.x);
        yy = OV027_FX_MUL_I(dir.y, dir.y);
        is_far = OV_BOOL_TEST(OV027_IS_TRUE(zz + (xx + yy) >= g_EnemyMakara_BatHoverParamsRaw[1]));
        angle_idx = StageActor_RandRange(actor, 3);
        Math_RotateVecY(&dir, g_EnemyMakara_BatHoverAngleTable[is_far][angle_idx]);
        if (dir.x || dir.y || dir.z)
            StageVec3_NormalizeHw(&dir, &dir);
        CurveVec3_ScaleFx32(&strafe_vel, &dir, &g_EnemyMakara_BatHoverSpeed);
        state->strafe_vel = strafe_vel;
        CurveVec3_ScaleFx32(&steer_vel, &dir, &g_EnemyMakara_BatHoverSteerSpeed);
        state->steer_vel = steer_vel;
    } else {
        zero_strafe.x = 0;
        zero_strafe.y = 0;
        zero_strafe.z = 0;
        state->strafe_vel = zero_strafe;
        zero_steer.x = 0;
        zero_steer.y = 0;
        zero_steer.z = 0;
        state->steer_vel = zero_steer;
    }
    StageEvent_StartTrack(state->actor, 0, 1, ENEMY_MAKARA_FX_ONE, 0);
    state->flap_count = 0;
    state->mid_flap_limit = StageActor_RandRange(actor, 2) + 2;
    angle_idx = StageActor_RandRange(actor, 2);
    state->end_flap_limit = state->mid_flap_limit + (angle_idx + 2);
}
