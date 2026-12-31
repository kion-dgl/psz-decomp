// FUN_overlay_29__02199e50 - readable. matched: src/ov029/FUN_overlay_29__02199e50.c
/* Update follower Korse formation movement toward its assigned Akorse escort slot. */
#define OV_SELF_02199E50
#include "psz_ov029.h"

void EnemyArca_KorseStrafeUpdateFollower(EnemyArcaKorseStrafeState *state)
{
    EnemyArcaKorseAi *ai = OV_PTR(EnemyArcaKorseAi *, state->ai_ctrl);
    void *actor = state->actor;
    EnemyArcaVec3 slot_delta, move_vec, steer_vec, eased_move, base_move, far_steer, near_move, near_steer;
    int ease, speed_lim_sq, temp_lim, base_lim_sq, dist_sq, turn_speed;
    long long xx, yy, zz;

    if (!EnemyArca_KorseCalcFormationOffset(state, ai->formation_slot, &slot_delta))
        return;
    EnemyArca_KorseEvalParabolaEase(&ease, actor, &state->elapsed, g_EnemyArca_KorseStrafeDurRefA);
    if (OV029_IS_TRUE(g_EnemyArca_KorseStrafeParams[0] < OV_S32(OV_U32(state->elapsed) << 1)))
        ease = ENEMY_ARCA_FX_ONE;
    Fx32_MulToDst(&base_lim_sq, &g_EnemyArca_KorseFollowerMoveSpeed, &g_EnemyArca_KorseFollowerMoveSpeed);
    Fx32_MulToDst(&temp_lim, &base_lim_sq, &ease);
    Fx32_MulToDst(&speed_lim_sq, &temp_lim, &ease);
    zz = OV_S64(slot_delta.z) * slot_delta.z;
    xx = OV_S64(slot_delta.x) * slot_delta.x;
    yy = OV_S64(slot_delta.y) * slot_delta.y;
    dist_sq = OV_S32((zz + 2048) >> 12) + (OV_S32((xx + 2048) >> 12) + OV_S32((yy + 2048) >> 12));
    if (OV029_IS_TRUE(dist_sq > speed_lim_sq)) {
        G8Vec3_NormalizeInPlace(&slot_delta);
        CurveVec3_ScaleFx32(&base_move, &slot_delta, &g_EnemyArca_KorseFollowerMoveSpeed);
        CurveVec3_ScaleFx32(&eased_move, &base_move, &ease);
        move_vec = eased_move;
        CurveVec3_ScaleFx32(&far_steer, &slot_delta, &g_EnemyArca_KorseFollowerTurnSpeed);
        steer_vec = far_steer;
    } else {
        CurveVec3_ScaleFx32(&near_move, &slot_delta, &ease);
        move_vec = near_move;
        G8Vec3_NormalizeInPlace(&slot_delta);
        CurveVec3_ScaleFx32(&near_steer, &slot_delta, &g_EnemyArca_KorseFollowerTurnSpeed);
        steer_vec = near_steer;
    }
    if (g_EnemyArca_KorseOrder.command == 1 && StageActor_GetDeltaToTarget(actor, EnemyArca_KorseAiGetTargetId(ai), &steer_vec) == 1) {
        G8Vec3_NormalizeInPlace(&steer_vec);
        turn_speed = g_EnemyArca_KorseStrafeParams[2];
        steer_vec.x = OV029_FX_MUL(steer_vec.x, turn_speed);
        steer_vec.y = OV029_FX_MUL(steer_vec.y, turn_speed);
        steer_vec.z = OV029_FX_MUL(steer_vec.z, turn_speed);
    }
    EnemyArca_KorseMoveByDir(actor, &move_vec);
    EnemyArca_KorseSteerTowardDir(actor, &steer_vec);
}
