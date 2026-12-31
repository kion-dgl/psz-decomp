// FUN_overlay_28__0219b60c - readable. matched: src/ov028/FUN_overlay_28__0219b60c.c
/* Enter Izmaela approach state, choosing a left, right, or straight dash toward target. */
#define OV_SELF_0219B60C
#include "psz_ov028.h"

void EnemyParu_IzmaelaApproachEnter(EnemyParuIzmaelaMoveState *state)
{
    EnemyParuIzmaelaAi *ai = OV_PTR(EnemyParuIzmaelaAi *, state->ai_ctrl);
    void *actor = state->actor;
    EnemyParuVec3 to_tgt, steer_vec, left_vel, left_dir, right_vel, right_dir, fwd_vel;
    int track_id;

    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &to_tgt)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (to_tgt.x || to_tgt.y || to_tgt.z)
        StageVec3_NormalizeHw(&to_tgt, &to_tgt);
    CurveVec3_ScaleFx32(&steer_vec, &to_tgt, &g_EnemyParu_IzmaelaApproachTurn);
    state->steer_dir = steer_vec;
    switch (StageActor_RandRange(actor, 4)) {
    case 0:
        track_id = 5;
        left_dir = to_tgt;
        Math_RotateVecY(&left_dir, ENEMY_PARU_ANGLE_THREE_QUARTER);
        CurveVec3_ScaleFx32(&left_vel, &left_dir, &g_EnemyParu_IzmaelaApproachSpeed);
        state->move_vel = left_vel;
        break;
    case 1:
        track_id = 4;
        right_dir = to_tgt;
        Math_RotateVecY(&right_dir, ENEMY_PARU_ANGLE_QUARTER);
        CurveVec3_ScaleFx32(&right_vel, &right_dir, &g_EnemyParu_IzmaelaApproachSpeed);
        state->move_vel = right_vel;
        break;
    default:
        track_id = 2;
        CurveVec3_ScaleFx32(&fwd_vel, &to_tgt, &g_EnemyParu_IzmaelaApproachSpeed);
        state->move_vel = fwd_vel;
        break;
    }
    StageEvent_StartTrack(state->actor, 0, track_id, ENEMY_PARU_FX_ONE, 0);
    state->elapsed = 0;
}
