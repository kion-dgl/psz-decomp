// FUN_overlay_28__02199f7c - readable. matched: src/ov028/FUN_overlay_28__02199f7c.c
/* Enter Bolix charge state, computing steer vector and armored/uncurled forward speed. */
#define OV_SELF_02199F7C
#include "psz_ov028.h"

void EnemyParu_BolixChargeEnter(EnemyParuBolixChargeState *state)
{
    EnemyParuBolixAi *ai = OV_PTR(EnemyParuBolixAi *, state->ai_ctrl);
    EnemyParuBolixActor *actor = OV_PTR(EnemyParuBolixActor *, state->actor);
    EnemyParuVec3 to_tgt, steer_vec;
    int steer_rate, track_id;

    if (!StageActor_GetDeltaToTarget(actor, ai->target_handle, &to_tgt)) {
        StageStateMachine_QueueDefault(ai);
        return;
    }
    if (to_tgt.x || to_tgt.y || to_tgt.z)
        StageVec3_NormalizeHw(&to_tgt, &to_tgt);
    steer_rate = g_EnemyParu_BolixChargeSpeeds[0];
    steer_vec.x = OV028_FX_MUL_I(to_tgt.x, steer_rate);
    steer_vec.y = OV028_FX_MUL_I(to_tgt.y, steer_rate);
    steer_vec.z = OV028_FX_MUL_I(to_tgt.z, steer_rate);
    state->steer_vel = steer_vec;
    state->forward_speed = g_EnemyParu_BolixChargeSpeeds[2];
    track_id = 3;
    if (actor->armored_mode == 1) {
        state->forward_speed = g_EnemyParu_BolixChargeSpeeds[1];
        track_id = 4;
    }
    StageEvent_StartTrack(actor, 0, track_id, ENEMY_PARU_FX_ONE, 0);
}
