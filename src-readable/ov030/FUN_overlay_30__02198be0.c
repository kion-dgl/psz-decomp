// FUN_overlay_30__02198be0 - readable. matched: src/ov030/FUN_overlay_30__02198be0.c
/* Update Eulad strafe state: glide along sinusoidal hover pulse and transition to attack if facing target. */
#define OV_SELF_02198BE0
#include "psz_ov030.h"

void EnemyShrine_EuladStrafeUpdate(EnemyShrineEuladStrafeState *state)
{
    EnemyShrineVec3 move_step, prev_pos, target_pos, delta_vec, next_pos;
    int frame_dt, phase_fx, half_turn_fx, time_ratio, step_len, pulse_amp, sin_val;
    EnemyShrineActor *actor = state->actor;
    EnemyShrineSimpleAi *ai;
    const EnemyShrineVec3 *cur_pos;
    int step_scale, sc_idx, next_action;

    frame_dt = G8EnemyActor_GetSpeed(actor);
    half_turn_fx = 0x08000000;
    Fx32_DivPtr(&time_ratio, &state->elapsed, &g_EnemyShrine_EuladStrafePeriod);
    Fx32_MulToDst(&phase_fx, &half_turn_fx, &time_ratio);
    move_step = state->move_dir;
    sc_idx = OV_U16(OV_U32(phase_fx) >> 12);
    sin_val = g_EnemyShrine_SinCosTable[(sc_idx >> 4) * 2];
    Fx32_MulToDst(&pulse_amp, &sin_val, &g_EnemyShrine_EuladStrafeSpeed);
    Fx32_MulToDst(&step_len, &pulse_amp, &frame_dt);
    step_scale = step_len;
    move_step.x = OV030_FX_MUL_I(move_step.x, step_scale);
    move_step.y = OV030_FX_MUL_I(move_step.y, step_scale);
    move_step.z = OV030_FX_MUL_I(move_step.z, step_scale);
    cur_pos = &actor->pos;
    vec3_set(&next_pos, cur_pos->x + move_step.x, cur_pos->y + move_step.y, cur_pos->z + move_step.z);
    G8EnemyActor_SetPos(actor, &next_pos);
    StageAudio_PlaySfxAtPos(actor, 17, 1, &actor->pos, 0);
    state->elapsed += frame_dt;
    if (StageEvent_IsTrackEmpty(actor, 0)) {
        state->cycles_left -= 1;
        if (state->cycles_left == 0) {
            ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
            prev_pos = actor->pos;
            next_action = 0;
            if (EnemyShrine_EuladAiGetTargetPos(ai, &target_pos) == 1) {
                G10_Vec3Sub(&delta_vec, &target_pos, &prev_pos);
                if (EnemyShrine_EuladCalcYawDiff(actor, &delta_vec) < ENEMY_SHRINE_ANGLE_QUARTER)
                    next_action = 2;
            }
            ai->next_action = next_action;
            StageStateMachine_QueueDefault(ai);
        } else {
            StageEvent_StartTrack(actor, 0, 2, ENEMY_SHRINE_FX_ONE, 0);
            EnemyShrine_EuladStrafePickDir(state);
            state->elapsed = g_EnemyShrine_ZeroFx;
        }
    }
}
