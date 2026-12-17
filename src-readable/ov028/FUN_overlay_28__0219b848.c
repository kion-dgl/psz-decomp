// FUN_overlay_28__0219b848 - readable. matched: src/ov028/FUN_overlay_28__0219b848.c
/* Enter Izmaela backstep-orb state, computing retreat velocity and arming the orb. */
#define OV_SELF_0219B848
#include "psz_ov028.h"

void EnemyParu_IzmaelaBackstepEnter(EnemyParuIzmaelaMoveState *state)
{
    struct {
        EnemyParuVec3 steer_vec;
        EnemyParuVec3 retreat_vel;
        EnemyParuVec3 to_tgt;
    } work;
    EnemyParuIzmaelaAi *ai = OV_PTR(EnemyParuIzmaelaAi *, state->ai_ctrl);

    if (!StageActor_GetDeltaToTarget(state->actor, ai->target_handle, &work.to_tgt)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (work.to_tgt.x || work.to_tgt.y || work.to_tgt.z)
        StageVec3_NormalizeHw(&work.to_tgt, &work.to_tgt);
    CurveVec3_ScaleFx32(&work.retreat_vel, &work.to_tgt, g_EnemyParu_IzmaelaBackstepSpeed);
    state->move_vel = work.retreat_vel;
    CurveVec3_ScaleFx32(&work.steer_vec, &work.to_tgt, g_EnemyParu_IzmaelaBackstepTurn);
    state->steer_dir = work.steer_vec;
    StageEvent_StartTrack(state->actor, 0, 7, ENEMY_PARU_FX_ONE, 0);
    state->elapsed = 0;
    ai->orb_armed = 1;
}
