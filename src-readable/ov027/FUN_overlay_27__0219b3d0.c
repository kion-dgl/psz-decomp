// FUN_overlay_27__0219b3d0 - readable. matched: src/ov027/FUN_overlay_27__0219b3d0.c
/* Enter the Tiger strafe state: pick left/right close/far strafe variant around target. */
#define OV_SELF_0219B3D0
#define OV027_ARM_MATH_PRAGMA
#include "psz_ov027.h"

void EnemyMakara_TigerStrafeEnter(EnemyMakaraTimedState *state)
{
    EnemyMakaraTigerAi *ai = OV_PTR(EnemyMakaraTigerAi *, state->ai_ctrl);
    void *actor = state->actor;
    int target_id = ai->target_handle;
    int side_dot, dist_sq;
    EnemyMakaraVec3 dir, target_fwd;
    long long x2, y2, z2;

    if (!StageActor_GetDeltaToTarget(actor, target_id, &dir)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (!PartyActor_GetForwardVector(actor, target_id, &target_fwd)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    Math_RotateVecY(&dir, ENEMY_MAKARA_ANGLE_QUARTER);
    side_dot = Arm_VecDotV5(&target_fwd, &dir);
    z2 = OV_S64(dir.z) * dir.z;
    x2 = OV_S64(dir.x) * dir.x;
    y2 = OV_S64(dir.y) * dir.y;
    dist_sq = OV_S32(OV027_FX_ROUND_SHIFT_U(z2) + (OV027_FX_ROUND_SHIFT_U(x2) + OV027_FX_ROUND_SHIFT_U(y2)));
    if (side_dot < 0) {
        state->phase = OV027_ENUM_BOOL(dist_sq < g_EnemyMakara_TigerStrafeDistSq) ? 3 : 1;
        StageEvent_StartTrack(actor, 0, 4, ENEMY_MAKARA_FX_ONE, 0);
    } else {
        state->phase = OV027_ENUM_BOOL(dist_sq < g_EnemyMakara_TigerStrafeDistSq) ? 2 : 0;
        StageEvent_StartTrack(actor, 0, 3, ENEMY_MAKARA_FX_ONE, 0);
    }
}
