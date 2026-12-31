// FUN_overlay_30__0219a7d0 - readable. matched: src/ov030/FUN_overlay_30__0219a7d0.c
/* Update Phobos dash state: rotate toward target while gliding along the chosen dash heading. */
#define OV_SELF_0219A7D0
#include "psz_ov030.h"

void EnemyShrine_PhobosDashUpdate(EnemyShrinePhobosDashState *state)
{
    EnemyShrinePhobosActor *actor = state->actor;
    EnemyShrinePhobosAi *ai = OV_PTR(EnemyShrinePhobosAi *, state->ai_ctrl);
    int frame_dt = G8EnemyActor_GetSpeed(actor), dist_sq, move_step, turn_pos;
    EnemyShrineVec3 target_pos, delta_vec, glide_vec, next_pos;
    unsigned short yaw_gap, desired_yaw, cur_yaw, turn_step;
    int sc_idx;
    const short *trig_tbl;

    if (EnemyShrine_PhobosAiGetTargetPos(ai, &target_pos)) {
        cur_yaw = actor->yaw;
        G10_Vec3Sub(&delta_vec, &target_pos, &actor->pos);
        delta_vec.y = 0;
        G10_Vec3Length(&dist_sq, &delta_vec);
        G8Vec3_NormalizeInPlace(&delta_vec);
        desired_yaw = FX_AcosIdx(delta_vec.z);
        if (delta_vec.x < 0)
            desired_yaw = OV_U16(ENEMY_SHRINE_ANGLE_FULL - desired_yaw);
        yaw_gap = OV_U16(cur_yaw - desired_yaw);
        turn_pos = 0;
        if (yaw_gap >= ENEMY_SHRINE_ANGLE_HALF) {
            yaw_gap = OV_U16(ENEMY_SHRINE_ANGLE_FULL - yaw_gap);
            turn_pos = 1;
        }
        turn_step = OV030_FX_MUL_U16(state->turn_speed, frame_dt);
        if (yaw_gap >= turn_step) {
            if (turn_pos)
                desired_yaw = OV_U16(cur_yaw + turn_step);
            else
                desired_yaw = OV_U16(cur_yaw - turn_step);
        }
        actor->yaw = desired_yaw;
    }
    trig_tbl = g_EnemyShrine_SinCosTable;
    sc_idx = state->dash_yaw >> 4;
    glide_vec.x = trig_tbl[sc_idx * 2];
    glide_vec.y = 0;
    glide_vec.z = trig_tbl[sc_idx * 2 + 1];
    Fx32_MulToDst(&move_step, &g_EnemyShrine_PhobosDashSpeed, &frame_dt);
    CurveSpline_ScaleVec3InPlace(&glide_vec, &move_step);
    {
        EnemyShrineVec3 *cur_pos = &actor->pos;
        vec3_set(&next_pos, cur_pos->x + glide_vec.x, cur_pos->y + glide_vec.y, cur_pos->z + glide_vec.z);
    }
    G8EnemyActor_SetPos(actor, &next_pos);
}
