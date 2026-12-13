// FUN_overlay_23__0219b788 - readable. matched: src/ov023/FUN_overlay_23__0219b788.c
/* Turn and glide Mother toward its target at hover speed. */
#define OV_SELF_0219B788
#include "psz_ov023.h"

static inline int ov023_hover_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL_I(lhs, rhs);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherHoverUpdate(void *state_obj)
{
    void *actor_obj = OV_VPTR_AT(state_obj, 4);
    void *host_obj = OV_VPTR_AT(state_obj, 8);
    EnemyTowerVec3 tgt_pos, dir_vec, next_pos;
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);

    if (!EnemyTower_MotherAiGetTargetPos(host_obj, &tgt_pos))
        return;
    EnemyTowerVec3 *cur_pos = OV023_VEC3_PTR(actor_obj, 56);
    unsigned short cur_yaw = OV_U16_AT(actor_obj, 68);
    vec3_set(&dir_vec, tgt_pos.x - cur_pos->x, tgt_pos.y - cur_pos->y, tgt_pos.z - cur_pos->z);
    dir_vec.y = 0;
    int turn_pos;
    int tgt_dist = VecFx32_LengthV5(&dir_vec);
    if (dir_vec.x || dir_vec.y || dir_vec.z)
        StageVec3_NormalizeHw(&dir_vec, &dir_vec);
    unsigned short yaw_diff;
    unsigned short goal_yaw = FX_AcosIdx(dir_vec.z);
    if (dir_vec.x < 0)
        goal_yaw = OV_U16(0x10000 - goal_yaw);
    yaw_diff = OV_U16(cur_yaw - goal_yaw);
    turn_pos = 0;
    if (yaw_diff >= 0x8000) {
        yaw_diff = OV_U16(0x10000 - yaw_diff);
        turn_pos = 1;
    }
    unsigned short turn_step = OV_U16(ov023_hover_fx_mul(step_dt, 364));
    if (yaw_diff < 0x11c7)
        turn_step = OV_U16(OV_S32(turn_step * yaw_diff) / 0x11c7);
    if (yaw_diff >= turn_step) {
        if (turn_pos)
            goal_yaw = OV_U16(cur_yaw + turn_step);
        else
            goal_yaw = OV_U16(cur_yaw - turn_step);
    }
    OV_U16_AT(actor_obj, 68) = goal_yaw;

    int move_spd;
    int abs_diff;
    int fwd_step, back_step, neg_spd;
    if (OV_BOOL_TEST(tgt_dist > g_EnemyTower_MotherHoverParamsArr[1])) {
        Fx32_MulToDst(&fwd_step, &g_EnemyTower_MotherHoverParam2, &step_dt);
        move_spd = fwd_step;
    } else {
        neg_spd = -g_EnemyTower_MotherHoverParamsArr[2];
        Fx32_MulToDst(&back_step, &neg_spd, &step_dt);
        move_spd = back_step;
    }
    if (!(g_EnemyTower_MotherHoverInitGuard & 1)) {
        g_EnemyTower_MotherHoverParamsArr[0] = 0x2000;
        g_EnemyTower_MotherHoverInitGuard |= 1;
    }
    int dist_delta = tgt_dist - g_EnemyTower_MotherHoverParamsArr[1];
    Fx32_AbsToDst(&abs_diff, &dist_delta);
    if (OV_BOOL_TEST(abs_diff < g_EnemyTower_MotherHoverParamsArr[0])) {
        int damp_ratio;
        Fx32_DivPtr(&damp_ratio, &abs_diff, &g_EnemyTower_MotherHoverParam0);
        Fx32_MulInPlace(&move_spd, &damp_ratio);
    }
    int sin_idx = OV023_SINCOS_IDX(goal_yaw);
    int step_x = ov023_hover_fx_mul(g_EnemyTower_SinCosTable[sin_idx], move_spd);
    int step_z = ov023_hover_fx_mul(g_EnemyTower_SinCosTable[sin_idx + 1], move_spd);
    EnemyTowerVec3 *pos_ref = OV_PTR(EnemyTowerVec3 *, actor_obj);
    pos_ref = OV023_VEC3_PTR(actor_obj, 56);
    vec3_set(&next_pos, OV_S32_AT(actor_obj, 56) + step_x, pos_ref->y, pos_ref->z + step_z);
    G8EnemyActor_SetPos(actor_obj, &next_pos);
}

#ifdef __cplusplus
}
#endif
