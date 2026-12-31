// FUN_overlay_29__02199db0 - readable. matched: src/ov029/FUN_overlay_29__02199db0.c
/* Update Korse leader strafe motion along a rotated parabolic arc toward the target. */
#define OV_SELF_02199DB0
#include "psz_ov029.h"

void EnemyArca_KorseStrafeUpdateLeader(EnemyArcaKorseStrafeState *state)
{
    struct {
        int ease;
        EnemyArcaVec3 base_move;
        EnemyArcaVec3 steer_vec;
        EnemyArcaVec3 move_vec;
        EnemyArcaVec3 dir_vec;
    } frame;
    void *ai = state->ai_ctrl;
    void *actor = state->actor;

    if (!StageActor_GetDeltaToTarget(actor, EnemyArca_KorseAiGetTargetId(ai), &frame.dir_vec)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    G8Vec3_NormalizeInPlace(&frame.dir_vec);
    Math_RotateVecY(&frame.dir_vec, state->strafe_angle);
    EnemyArca_KorseEvalParabolaEase(&frame.ease, actor, &state->elapsed, g_EnemyArca_KorseStrafeParams);
    CurveVec3_ScaleFx32(&frame.base_move, &frame.dir_vec, &g_EnemyArca_KorseLeaderMoveSpeed);
    CurveVec3_ScaleFx32(&frame.move_vec, &frame.base_move, &frame.ease);
    CurveVec3_ScaleFx32(&frame.steer_vec, &frame.dir_vec, &g_EnemyArca_KorseLeaderTurnSpeed);
    EnemyArca_KorseMoveByDir(actor, &frame.move_vec);
    EnemyArca_KorseSteerTowardDir(actor, &frame.steer_vec);
    if (OV029_ENUM_BOOL(state->elapsed > g_EnemyArca_KorseStrafeDurLimit))
        StageStateMachine_QueueDefault(ai);
}
