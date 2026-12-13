// FUN_overlay_23__02199208 - readable. matched: src/ov023/FUN_overlay_23__02199208.c
/* Select the nearest target and queue Booma chase, swipe, or wander. */
#define OV_SELF_02199208
#include "psz_ov023.h"

void EnemyTower_BoomaAiUpdate(char *ai_host)
{
    char *actor_obj = OV023_CHAR_PTR_AT(ai_host, 4);
    int is_ready = !(OV_S32_AT(ai_host, 8) != OV_S32_AT(ai_host, 16));

    if (OV023_IS_NZ(is_ready)) {
        EnemyTowerVec3 actor_pos = OV023_VEC3_AT(actor_obj, 56);
        EnemyTowerVec3 tgt_pos;
        OV_S32_AT(ai_host, 80) = EnemyAI_FindNearestTarget(actor_obj, &actor_pos);
        if (OV023_IS_NZ(EnemyTower_BoomaAiGetTargetPos(ai_host, &tgt_pos))) {
            int diff_y = OV023_VOLATILE_VEC3_PTR(&tgt_pos)->y - actor_pos.y;
            int diff_z = OV023_VOLATILE_VEC3_PTR(&tgt_pos)->z - actor_pos.z;
            int diff_x = tgt_pos.x - actor_pos.x;
            long long sq_z = OV_S64(diff_z) * diff_z;
            long long sq_x = OV_S64(diff_x) * diff_x;
            long long sq_y = OV_S64(diff_y) * diff_y;
            int dist_sq = OV023_FX_ROUND_SHIFT(sq_z)
                + (OV023_FX_ROUND_SHIFT(sq_x) + OV023_FX_ROUND_SHIFT(sq_y));
            int ai_phase = OV_S32_AT(ai_host, 76);
            if (OV_U32(ai_phase - 1) <= 1 && OV023_IS_NZ(is_ready = !(dist_sq >= g_EnemyTower_BoomaRangeParams[3]))) {
                OV_S32_AT(ai_host, 76) = 3;
                StageStateMachine_QueueNext(ai_host, OV_U32_AT(ai_host, 60));
            } else if (ai_phase == 1) {
                OV_S32_AT(ai_host, 76) = 2;
                StageStateMachine_QueueNext(ai_host, OV_U32_AT(ai_host, 56));
            } else if (ai_phase == 3 && OV023_IS_NZ(is_ready = !(dist_sq >= g_EnemyTower_BoomaRangeParams[1]))) {
                OV_S32_AT(ai_host, 76) = 4;
                StageStateMachine_QueueNext(ai_host, OV_U32_AT(ai_host, 64));
            } else {
                OV_S32_AT(ai_host, 76) = 1;
                StageStateMachine_QueueNext(ai_host, OV_U32_AT(ai_host, 52));
            }
        } else {
            OV_S32_AT(ai_host, 76) = 1;
            StageStateMachine_QueueNext(ai_host, OV_U32_AT(ai_host, 52));
        }
    }
}
