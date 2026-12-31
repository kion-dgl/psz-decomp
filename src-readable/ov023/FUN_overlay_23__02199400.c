// FUN_overlay_23__02199400 - readable. matched: src/ov023/FUN_overlay_23__02199400.c
/* Steer during the Booma swipe, manage its hitbox, and finish. */
#define OV_SELF_02199400
#include "psz_ov023.h"

static inline int ov023_swipe_fxmul(long long lhs, long long rhs)
{
    return OV023_FX_ROUND_SHIFT(lhs * rhs);
}

void EnemyTower_BoomaSwipeUpdate(unsigned char *state_obj)
{
    EnemyTowerVec3 tgt_pos;
    EnemyTowerVec3 cur_pos;
    EnemyTowerVec3 hit_pos;
    unsigned char *actor_obj = OV023_U8_PTR_AT(state_obj, 4);
    void *host_obj = OV_VPTR_AT(state_obj, 8);
    int sin_idx;
    long long reach_dist;

    if (OV_S32_AT(state_obj, 12) == 0) {
        if (EnemyTower_BoomaAiGetTargetPos(host_obj, &tgt_pos))
            EnemyTower_BoomaTurnToward(actor_obj, &tgt_pos, 0x5000);

        if (OV_S32_AT(state_obj, 20) >= 0x2d000 && OV_S32_AT(state_obj, 16) == -1) {
            cur_pos = OV023_CVEC3_AT(actor_obj, 56);
            sin_idx = OV023_SINCOS_IDX_SHIFT(OV_U16_AT(actor_obj, 68));
            reach_dist = g_EnemyTower_BoomaSwipeParams[0];
            OV_S32_AT(state_obj, 16) = EffectPool_AllocSlot(actor_obj, 0, 0, 0);

            hit_pos.x = cur_pos.x + ov023_swipe_fxmul(g_EnemyTower_SinCosTable[sin_idx], reach_dist);
            hit_pos.y = cur_pos.y;
            hit_pos.z = cur_pos.z + ov023_swipe_fxmul(g_EnemyTower_SinCosTable[sin_idx + 1], reach_dist);
            ColliderPool_SetSlotPos(actor_obj, OV_S32_AT(state_obj, 16), &hit_pos);
        }

        OV_S32_AT(state_obj, 20) += G8EnemyActor_GetSpeed(actor_obj);
    }

    if (StageEvent_IsTrackEmpty(actor_obj, 0)) {
        if (OV_S32_AT(state_obj, 12) == 0) {
            if (ColliderPool_GetSlotState(actor_obj, OV_S32_AT(state_obj, 16)) > 0) {
                StageEvent_StartTrack(actor_obj, 0, 7, ENEMY_TOWER_FX_ONE, 0);
                OV_S32_AT(state_obj, 12) = 1;
            } else {
                StageEvent_StartTrack(actor_obj, 0, 8, ENEMY_TOWER_FX_ONE, 0);
                OV_S32_AT(state_obj, 12) = 2;
            }

            if (OV_S32_AT(state_obj, 16) != -1) {
                ColliderPool_ReleaseSlot(actor_obj, OV_S32_AT(state_obj, 16));
                OV_S32_AT(state_obj, 16) = -1;
            }
        } else
            StageStateMachine_QueueDefault(host_obj);
    }
}
