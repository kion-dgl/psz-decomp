// FUN_overlay_28__0219ba70 - readable. matched: src/ov028/FUN_overlay_28__0219ba70.c
/* Orbit Izmaela around its target with an eased speed envelope during strafe. */
#define OV_SELF_0219BA70
#include "psz_ov028.h"

void EnemyParu_IzmaelaStrafeUpdate(EnemyParuIzmaelaStrafeState *state)
{
    struct {
        int env_scale;
        int move_speed;
        EnemyParuVec3 sfx_pos;
        EnemyParuVec3 orbit_vel;
        EnemyParuVec3 steer_vec;
        EnemyParuVec3 to_tgt;
    } work;
    EnemyParuIzmaelaAi *ai = OV_PTR(EnemyParuIzmaelaAi *, state->ai_ctrl);
    EnemyParuIzmaelaActor *actor = OV_PTR(EnemyParuIzmaelaActor *, state->actor);

    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &work.to_tgt)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (work.to_tgt.x || work.to_tgt.y || work.to_tgt.z)
        StageVec3_NormalizeHw(&work.to_tgt, &work.to_tgt);
    CurveVec3_ScaleFx32(&work.steer_vec, &work.to_tgt, g_EnemyParu_IzmaelaStrafeTurn);
    EnemyParu_IzmaelaSteerByDir(actor, &work.steer_vec);
    Math_RotateVecY(&work.to_tgt, state->strafe_angle);
    EnemyParu_IzmaelaCalcEaseEnvelope(&work.env_scale, actor, &state->elapsed, g_EnemyParu_IzmaelaStrafeDur);
    Fx32_MulToDst(&work.move_speed, &work.env_scale, g_EnemyParu_IzmaelaStrafeSpeed);
    CurveVec3_ScaleFx32(&work.orbit_vel, &work.to_tgt, &work.move_speed);
    EnemyParu_IzmaelaMoveByDir(actor, &work.orbit_vel);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(ai);
    work.sfx_pos = actor->pos;
    StageAudio_PlaySfxAtPos(actor, 14, 1, &work.sfx_pos, 0);
    state->elapsed += G8EnemyActor_GetSpeed(actor);
}
