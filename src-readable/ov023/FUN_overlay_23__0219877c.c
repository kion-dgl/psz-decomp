// FUN_overlay_23__0219877c - readable. matched: src/ov023/FUN_overlay_23__0219877c.c
/* Step the Rappy flee phases, sprint away, and mark completion. */
#define OV_SELF_0219877C
#define OV023_CUSTOM_ZERO_FX
#include "psz_ov023.h"

#pragma block_assign on
#pragma always_inline on

namespace ov023_flee_ns { extern "C" int g_EnemyTower_RappyFleeParams[]; }

static inline int ov023_flee_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL_I(lhs, rhs);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyFleeUpdate(EnemyTowerFleeState *state_obj)
{
    EnemyTowerVec3Cpp move_dir;
    int step_dt, run_speed;
    unsigned int goal_yaw, cur_yaw;
    EnemyTowerFleeActor *actor_obj = state_obj->actor;

    step_dt = G8EnemyActor_GetSpeed(actor_obj);

    switch (state_obj->phase) {
    case 0:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            state_obj->timer.v = FieldRand_Mod(OV023_RAPPY_FLEE_DELAY) + OV023_RAPPY_FLEE_DELAY;
            state_obj->phase = 1;
        }
        break;
    case 1:
        state_obj->timer.v -= step_dt;
        if (state_obj->timer <= g_EnemyTower_ZeroFx) {
            state_obj->timer.v = FieldRand_Mod(OV023_RAPPY_FLEE_DELAY) + OV023_RAPPY_FLEE_DELAY;
            StageEvent_StartTrack(actor_obj, 0, 7, ENEMY_TOWER_FX_ONE, 0);
            state_obj->phase = 2;
        }
        break;
    case 2:
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            int sin_idx;
            int scaled_spd;
            state_obj->timer.v = g_EnemyTower_RappyFleeParams[1];
            StageEvent_StartTrack(actor_obj, 0, 3, 0x2400, 0);
            state_obj->phase = 3;
            state_obj->desired = OV_U16(FieldRand_Mod(0x10000));
            sin_idx = OV023_SINCOS_IDX(state_obj->desired);
            move_dir.x = g_EnemyTower_SinCosTable[sin_idx];
            move_dir.y = 0;
            move_dir.z = g_EnemyTower_SinCosTable[sin_idx + 1];
            state_obj->dir = move_dir;
            Fx32_MulToDst(&run_speed, ov023_flee_ns::g_EnemyTower_RappyFleeParams, &step_dt);
            scaled_spd = run_speed;
            state_obj->dir.x = ov023_flee_fx_mul(state_obj->dir.x, scaled_spd);
            state_obj->dir.y = ov023_flee_fx_mul(state_obj->dir.y, scaled_spd);
            state_obj->dir.z = ov023_flee_fx_mul(state_obj->dir.z, scaled_spd);
            EnemyTower_RappyMarkEscaped(actor_obj);
            G9EnemyPart_SetHitFlag(actor_obj, 0, 1);
            ColliderList_SetSlotActive(actor_obj, 0, 1);
            G9EnemyPart_SetGuardFlag(actor_obj, 0, 1);
        }
        break;
    case 3:
        state_obj->timer.v -= step_dt;
        if (state_obj->timer > g_EnemyTower_ZeroFx) {
            unsigned short yaw_diff;
            unsigned short turn_step;
            int turn_pos = 1;
            cur_yaw = actor_obj->yaw;
            goal_yaw = state_obj->desired;
            yaw_diff = OV_U16(goal_yaw - cur_yaw);
            if (yaw_diff >= 0x8000) {
                yaw_diff = OV_U16(0x10000 - yaw_diff);
                turn_pos = 0;
            }
            turn_step = OV_U16(ov023_flee_fx_mul(step_dt, 0xaaa));
            if (yaw_diff >= turn_step) {
                if (turn_pos)
                    goal_yaw = OV_U16(cur_yaw + turn_step);
                else
                    goal_yaw = OV_U16(cur_yaw - turn_step);
            }
            actor_obj->yaw = OV_U16(goal_yaw);
            EnemyTowerVec3Cpp &actor_pos = actor_obj->pos;
            actor_pos = actor_pos + state_obj->dir;
        } else
            actor_obj->flags |= ENEMY_TOWER_FLAG_DEAD_DONE;
        break;
    }
}

#ifdef __cplusplus
}
#endif
