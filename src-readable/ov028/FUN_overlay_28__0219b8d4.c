// FUN_overlay_28__0219b8d4 - readable. matched: src/ov028/FUN_overlay_28__0219b8d4.c
/* Move and steer Izmaela with an eased velocity envelope during backstep-orb. */
#define OV_SELF_0219B8D4
#include "psz_ov028.h"

void EnemyParu_IzmaelaBackstepUpdate(EnemyParuIzmaelaMoveState *state)
{
    EnemyParuIzmaelaActor *actor = OV_PTR(EnemyParuIzmaelaActor *, state->actor);
    struct {
        int env_scale;
        EnemyParuVec3 sfx_pos;
        EnemyParuVec3 step_vel;
    } work;

    EnemyParu_IzmaelaCalcEaseEnvelope(&work.env_scale, actor, &state->elapsed, g_EnemyParu_IzmaelaBackstepDur);
    CurveVec3_ScaleFx32(&work.step_vel, &state->move_vel, &work.env_scale);
    EnemyParu_IzmaelaMoveByDir(actor, &work.step_vel);
    EnemyParu_IzmaelaSteerByDir(actor, &state->steer_dir);
    if (StageEvent_IsTrackEnding(actor, 0))
        StageStateMachine_QueueDefault(state->ai_ctrl);
    work.sfx_pos = actor->pos;
    StageAudio_PlaySfxAtPos(actor, 14, 1, &work.sfx_pos, 0);
    state->elapsed += G8EnemyActor_GetSpeed(actor);
}
