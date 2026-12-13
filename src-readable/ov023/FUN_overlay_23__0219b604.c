// FUN_overlay_23__0219b604 - readable. matched: src/ov023/FUN_overlay_23__0219b604.c
/* Track and turn Mother toward its target during the ranged shot. */
#define OV_SELF_0219B604
#define OV023_ARM_0205C8CC
#define OV023_ARM_0205CC08
#include "psz_ov023.h"

#pragma always_inline on

static inline int ov023_shot_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL_I(lhs, rhs);
}

static inline void ov023_shot_vec_norm(EnemyTowerVec3LenCpp *vec)
{
    if (vec->x || vec->y || vec->z)
        StageVec3_NormalizeHw(vec, vec);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_MotherShotUpdate(EnemyTowerShotState *state_obj)
{
    EnemyTowerShotActor *actor_obj = state_obj->actor;
    void *host_obj = state_obj->owner;
    EnemyTowerVec3LenCpp tgt_pos, dir_vec;
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);
    EnemyTowerVec3LenCpp *cur_pos = &actor_obj->pos;
    unsigned short cur_yaw = actor_obj->yaw;

    if (!EnemyTower_MotherAiGetTargetPos(host_obj, &tgt_pos))
        return;
    vec3_set(&dir_vec, tgt_pos.x - cur_pos->x, tgt_pos.y - cur_pos->y, tgt_pos.z - cur_pos->z);
    dir_vec.y = 0;
    if (dir_vec.len_sq() <= 0)
        return;
    ov023_shot_vec_norm(&dir_vec);
    unsigned short goal_yaw = FX_AcosIdx(dir_vec.z);
    if (dir_vec.x < 0)
        goal_yaw = OV_U16(0x10000 - goal_yaw);
    unsigned short yaw_diff = OV_U16(goal_yaw - cur_yaw);
    int turn_pos = 1;
    if (yaw_diff >= 0x8000) {
        yaw_diff = OV_U16(0x10000 - yaw_diff);
        turn_pos = 0;
    }
    unsigned short turn_step = OV_U16(ov023_shot_fx_mul(step_dt, 0x1c7));
    if (yaw_diff >= turn_step) {
        if (turn_pos)
            goal_yaw = OV_U16(cur_yaw + turn_step);
        else
            goal_yaw = OV_U16(cur_yaw - turn_step);
    }
    actor_obj->yaw = goal_yaw;
}

#ifdef __cplusplus
}
#endif
