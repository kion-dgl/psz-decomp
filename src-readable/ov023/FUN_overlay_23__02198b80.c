// FUN_overlay_23__02198b80 - readable. matched: src/ov023/FUN_overlay_23__02198b80.c
/* Steer the walking Rappy toward its target until the timer expires. */
#define OV_SELF_02198B80
#include "psz_ov023.h"

#pragma always_inline on

static inline int ov023_roam_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL_I(lhs, rhs);
}

static inline void ov023_roam_vec_norm(EnemyTowerVec3LenCpp *vec)
{
    if (vec->x || vec->y || vec->z)
        StageVec3_NormalizeHw(vec, vec);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyRoamTickWalk(void *state_obj)
{
    void *actor_obj = OV_VPTR_AT(state_obj, 4);
    void *host_obj = OV_VPTR_AT(state_obj, 8);
    EnemyTowerVec3LenCpp target_pos, dir_vec, next_pos;
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);

    if (EnemyTower_RappyAiGetTargetPos(host_obj, &target_pos)) {
        EnemyTowerVec3LenCpp *cur_actor_pos = OV_PTR(EnemyTowerVec3LenCpp *, OV023_PTR_ADD(actor_obj, 56));
        unsigned short facing_yaw = OV_U16_AT(actor_obj, 68);
        vec3_set(&dir_vec, target_pos.x - cur_actor_pos->x, target_pos.y - cur_actor_pos->y, target_pos.z - cur_actor_pos->z);
        dir_vec.y = 0;
        int dist_sq = dir_vec.len_sq();
        ov023_roam_vec_norm(&dir_vec);
        unsigned short yaw_delta;
        unsigned short goal_yaw = FX_AcosIdx(dir_vec.z);
        if (dir_vec.x < 0)
            goal_yaw = OV_U16(0x10000 - goal_yaw);
        yaw_delta = OV_U16(facing_yaw - goal_yaw);
        int turn_pos = 0;
        if (yaw_delta >= 0x8000) {
            yaw_delta = OV_U16(0x10000 - yaw_delta);
            turn_pos = 1;
        }
        unsigned short turn_step = OV_U16(ov023_roam_fx_mul(step_dt, 0x1c7));
        if (yaw_delta >= turn_step) {
            if (turn_pos)
                goal_yaw = OV_U16(facing_yaw + turn_step);
            else
                goal_yaw = OV_U16(facing_yaw - turn_step);
        }
        OV_U16_AT(actor_obj, 68) = goal_yaw;
        if (OV_BOOL_TEST(dist_sq > g_EnemyTower_RappyRoamStopDistSq)) {
            int move_speed;
            Fx32_MulToDst(&move_speed, &g_EnemyTower_RappyRoamMoveSpeed, &step_dt);
            int sin_idx = OV023_SINCOS_IDX(goal_yaw);
            int step_x = ov023_roam_fx_mul(g_EnemyTower_SinCosTable[sin_idx], move_speed);
            int step_z = ov023_roam_fx_mul(g_EnemyTower_SinCosTable[sin_idx + 1], move_speed);
            EnemyTowerVec3LenCpp *pos_ref = OV_PTR(EnemyTowerVec3LenCpp *, actor_obj);
            pos_ref = OV_PTR(EnemyTowerVec3LenCpp *, OV023_PTR_ADD(actor_obj, 56));
            vec3_set(&next_pos, OV_S32_AT(actor_obj, 56) + step_x, pos_ref->y, pos_ref->z + step_z);
            G8EnemyActor_SetPos(actor_obj, &next_pos);
        }
    }
    OV_S32_AT(state_obj, 16) -= step_dt;
    if (OV_BOOL_TEST(OV_S32_AT(state_obj, 16) <= g_EnemyTower_ZeroFx))
        EnemyTower_RappyRoamStartIdle(state_obj);
}

#ifdef __cplusplus
}
#endif
