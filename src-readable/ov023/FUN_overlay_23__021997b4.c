// FUN_overlay_23__021997b4 - readable. matched: src/ov023/FUN_overlay_23__021997b4.c
/* Steer and advance the Booma toward its target until close or done. */
#define OV_SELF_021997B4
#include "psz_ov023.h"

#pragma always_inline on

static inline int ov023_chase_fx_mul(int lhs, int rhs)
{
    return OV023_FX_MUL_I(lhs, rhs);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_BoomaChaseUpdate(void *state_obj)
{
    void *host_obj = OV_VPTR_AT(state_obj, 8);
    void *actor_obj = OV_VPTR_AT(state_obj, 4);
    int is_done = 0;
    EnemyTowerVec3UnionCpp tgt_pos, cur_pos, step_vel, diff_vec, next_pos;

    if (EnemyTower_BoomaAiGetTargetPos(host_obj, &tgt_pos)) {
        EnemyTower_BoomaTurnToward(actor_obj, &tgt_pos, 0x5000);
        int sin_idx = OV023_SINCOS_IDX(OV_U16_AT(actor_obj, 68));
        int move_spd = ov023_chase_fx_mul(G8EnemyActor_GetSpeed(actor_obj), 0x19a);
        vec3_set(&step_vel,
            ov023_chase_fx_mul(g_EnemyTower_SinCosTable[sin_idx], move_spd),
            0,
            ov023_chase_fx_mul(g_EnemyTower_SinCosTable[sin_idx + 1], move_spd));
        EnemyTowerVec3UnionCpp *pos_ref = OV_PTR(EnemyTowerVec3UnionCpp *, OV023_PTR_ADD(actor_obj, 56));
        vec3_set(&next_pos, OV_S32_AT(actor_obj, 56) + step_vel.x, pos_ref->y + step_vel.y, pos_ref->z + step_vel.z);
        G8EnemyActor_SetPos(actor_obj, &next_pos);
        cur_pos = *OV_PTR(EnemyTowerVec3UnionCpp *, OV023_PTR_ADD(actor_obj, 56));
        vec3_set(&diff_vec,
            OV023_VOLATILE_VEC3U_PTR(&tgt_pos)->x - cur_pos.x,
            OV023_VOLATILE_VEC3U_PTR(&tgt_pos)->y - cur_pos.y,
            OV023_VOLATILE_VEC3U_PTR(&tgt_pos)->z - cur_pos.z);
        int dist_sq = diff_vec.len_sq();
        if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
            if (OV_S32_AT(state_obj, 12) > 0x3c000 || OV_BOOL_TEST(dist_sq < g_EnemyTower_BoomaChaseStopDist))
                is_done = 1;
            else
                StageEvent_StartTrack(actor_obj, 0, 3, ENEMY_TOWER_FX_ONE, 0);
        }
        OV_S32_AT(state_obj, 12) += G8EnemyActor_GetSpeed(actor_obj);
    } else
        is_done = 1;

    if (is_done)
        StageStateMachine_QueueDefault(host_obj);
}

#ifdef __cplusplus
}
#endif
