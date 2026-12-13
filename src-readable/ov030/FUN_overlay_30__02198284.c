// FUN_overlay_30__02198284 - readable. matched: src/ov030/FUN_overlay_30__02198284.c
/* Update Eulid move state: steer toward target, advance forward, and transition to attack in range. */
#pragma opt_propagation off
#define OV_SELF_02198284
#include "psz_ov030.h"

void EnemyShrine_EulidMoveUpdate(EnemyShrineEulidMoveState *state)
{
    EnemyShrineVec3 aim_target, cur_pos, check_target, diff_vec, next_pos;
    int frame_dt, move_speed, range_sq, alt_range_sq, forward_step;
    EnemyShrineSimpleAi *ai = OV_PTR(EnemyShrineSimpleAi *, state->ai_ctrl);
    EnemyShrineActor *actor = state->actor;
    int turn_rate;
    unsigned int align_cone;
    int sc_idx;

    frame_dt = G8EnemyActor_GetSpeed(actor);
    move_speed = g_EnemyShrine_EulidMoveParams[3];
    turn_rate = 0x300;
    Fx32_MulToDst(&range_sq, &g_EnemyShrine_EulidNormalRange, &g_EnemyShrine_EulidNormalRange);
    align_cone = 0x1000;
    if (state->enraged_mode == 1) {
        move_speed = g_EnemyShrine_EulidMoveParams[1];
        turn_rate = 0x500;
        Fx32_MulToDst(&alt_range_sq, &g_EnemyShrine_EulidEnragedRange, &g_EnemyShrine_EulidEnragedRange);
        range_sq = alt_range_sq;
        align_cone = 0x3000;
    }
    if (EnemyShrine_EulidAiGetTargetPos(ai, &aim_target) == 1)
        EnemyShrine_EulidTurnToward(actor, &aim_target, OV_U32(turn_rate), 0u);
    sc_idx = (actor->yaw >> 4) * 2;
    Fx32_MulToDst(&forward_step, &move_speed, &frame_dt);
    {
        long long step_fx = forward_step;
        EnemyShrineVec3 *pos_ref = OV030_ADDR_PASSTHRU(EnemyShrineVec3 *, &actor->pos);
        int sin_val = g_EnemyShrine_SinCosTable[sc_idx];
        long long prod_x = OV_S64(sin_val) * step_fx;
        int cos_val = g_EnemyShrine_SinCosTable[sc_idx + 1];
        long long prod_z = OV_S64(cos_val) * step_fx;
        vec3_set(&next_pos,
                 actor->pos.x + OV030_FX_ROUND_LL(prod_x),
                 pos_ref->y,
                 pos_ref->z + OV030_FX_ROUND_LL(prod_z));
    }
    G8EnemyActor_SetPos(actor, &next_pos);
    if (OV030_ENUM_BOOL(g_EnemyShrine_ZeroFx >= state->timer)) {
        ai->next_action = 2;
        StageStateMachine_QueueDefault(ai);
    } else {
        cur_pos = actor->pos;
        if (EnemyShrine_EulidAiGetTargetPos(ai, &check_target) == 1) {
            long long dy, dx, dz, zz, xx, yy;
            int dist_sq;
            vec3_set(&diff_vec, check_target.x - cur_pos.x, check_target.y - cur_pos.y, check_target.z - cur_pos.z);
            dy = diff_vec.y;
            dx = diff_vec.x;
            dz = diff_vec.z;
            zz = dz * dz;
            xx = dx * dx;
            yy = dy * dy;
            dist_sq = OV030_FX_ROUND_LL(zz) + (OV030_FX_ROUND_LL(xx) + OV030_FX_ROUND_LL(yy));
            if (OV030_ENUM_BOOL(range_sq > dist_sq) && align_cone > EnemyShrine_EulidCalcYawDiff(actor, &diff_vec)) {
                ai->next_action = 2;
                StageStateMachine_QueueDefault(ai);
            }
        }
    }
    state->timer -= frame_dt;
}
