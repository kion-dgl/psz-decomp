// FUN_overlay_23__0219cb84 - readable. matched: src/ov023/FUN_overlay_23__0219cb84.c
/* Steer Mother yaw toward its target during the glide-combo attack. */
#define OV_SELF_0219CB84
#define OV023_ARM_0205C86C
#define OV023_ARM_0205CC08
#include "psz_ov023.h"

static inline int ov023_steer_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL_I(lhs, rhs);
}

void EnemyTower_MotherGlideSteerYaw(EnemyTowerGlideState *state_obj)
{
    EnemyTowerGlideActor *actor_obj = state_obj->actor;
    EnemyTowerGlideHost *host_obj = state_obj->host;
    EnemyTowerVec3 *cur_pos = &actor_obj->pos;
    unsigned short cur_yaw = actor_obj->yaw;
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);
    EnemyTowerVec3 tgt_pos, dir_vec;
    int turn_pos;
    unsigned short goal_yaw, yaw_diff, turn_step;

    if (!G10_ActorGetWorldPos(host_obj->target_id, &tgt_pos))
        return;
    G10_Vec3Sub(&dir_vec, &tgt_pos, cur_pos);
    VecFx32_LengthV5(&dir_vec);
    G8Vec3_NormalizeInPlace(&dir_vec);

    goal_yaw = FX_AcosIdx(dir_vec.z);
    if (dir_vec.x < 0)
        goal_yaw = OV_U16(0x10000 - goal_yaw);
    turn_pos = 1;
    yaw_diff = OV_U16(goal_yaw - cur_yaw);
    if (yaw_diff >= 0x8000) {
        yaw_diff = OV_U16(0x10000 - yaw_diff);
        turn_pos = 0;
    }
    turn_step = OV_U16(ov023_steer_fx_mul(step_dt, 0x38e));
    if (yaw_diff >= turn_step) {
        if (turn_pos)
            goal_yaw = OV_U16(cur_yaw + turn_step);
        else
            goal_yaw = OV_U16(cur_yaw - turn_step);
    }
    actor_obj->yaw = goal_yaw;
}
