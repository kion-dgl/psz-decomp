// FUN_overlay_23__021984e8 - readable. matched: src/ov023/FUN_overlay_23__021984e8.c
/* Wait for player proximity or timeout, then drop in and alert Rappy. */
#define OV_SELF_021984E8
#include "psz_ov023.h"

#pragma always_inline on

static inline int ov023_ambush_ge(int lhs, int rhs)
{
    return OV_BOOL_TEST(lhs >= rhs);
}

static inline int ov023_ambush_le(int lhs, int rhs)
{
    return OV_BOOL_TEST(lhs <= rhs);
}

#ifdef __cplusplus
extern "C" {
#endif

void EnemyTower_RappyAmbushUpdate(EnemyTowerAmbushState *state_obj)
{
    EnemyTowerAmbushActor *actor_obj = state_obj->actor;
    void *host_obj = state_obj->owner;
    int slot_idx;
    char *pool_mgr = OV023_PTR_ADD(g_EnemyTower_EnemyPoolMgr, 116);
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);

    switch (state_obj->phase) {
    case 0:
        state_obj->timer += ENEMY_TOWER_FX_ONE;
        if (ov023_ambush_ge(state_obj->timer, g_EnemyTower_RappyAmbushParams[3])) {
            short screen_pos[2];
            SubHud_CalcSpatialAudio(screen_pos, SubHud_GetGlobalContext(), &actor_obj->pos, 0);
            StageAudio_PlayCue(20, 0, screen_pos[0], screen_pos[1], 4);
            ModelPartList_SetPartVisible(actor_obj, 0, 1);
            G9EnemyPart_SetHitFlag(actor_obj, 0, 1);
            StageEvent_StartTrack(actor_obj, 0, 0, ENEMY_TOWER_FX_ONE, 0);
            state_obj->timer = g_EnemyTower_ZeroFx;
            state_obj->phase = 1;
        }
        break;
    case 1:
        state_obj->timer += step_dt;
        if (ov023_ambush_ge(state_obj->timer, g_EnemyTower_RappyAmbushParams[2])) {
            ColliderList_SetSlotActive(actor_obj, 0, 1);
            state_obj->phase = 2;
        }
        break;
    case 2:
        for (slot_idx = 0; slot_idx <= 3; slot_idx++) {
            EnemyTowerAmbushPlayer *party_member = OV_PTR(EnemyTowerAmbushPlayer *, G8Party_GetSlotActor(slot_idx));
            if (party_member) {
                const EnemyTowerVec3Cpp &actor_pos = actor_obj->pos;
                const EnemyTowerVec3Cpp &member_pos = party_member->pos;
                int diff_z = OV023_VOLATILE_S32(member_pos.z) - actor_pos.z;
                int diff_y = member_pos.y - actor_pos.y;
                int diff_x = member_pos.x - actor_pos.x;
                long long sq_z = OV_S64(diff_z) * diff_z;
                long long sq_x = OV_S64(diff_x) * diff_x;
                long long sq_y = OV_S64(diff_y) * diff_y;
                int dist_sq = OV023_FX_ROUND_SHIFT_LL(sq_z)
                    + (OV023_FX_ROUND_SHIFT_LL(sq_x) + OV023_FX_ROUND_SHIFT_LL(sq_y));
                if (ov023_ambush_le(dist_sq, g_EnemyTower_RappyAmbushParams[0]))
                    FieldCache_InsertOrUpdate(pool_mgr, actor_obj->id, 3, 0, 0, 0);
            }
        }
        if (ActionEntryPool_CountByKey(pool_mgr, 3) > 0) {
            unsigned long long rng_step = g_EnemyTower_RngState[1] * g_EnemyTower_RngState[0] + g_EnemyTower_RngState[2];
            g_EnemyTower_RngState[0] = rng_step;
            state_obj->timer = OV_S32(((rng_step >> 32) * 0x25800ULL) >> 32);
            state_obj->phase = 3;
        }
        break;
    case 3:
        state_obj->timer -= step_dt;
        if (ov023_ambush_le(state_obj->timer, g_EnemyTower_ZeroFx)) {
            StageEvent_StartTrack(actor_obj, 0, 1, ENEMY_TOWER_FX_ONE, 0);
            state_obj->phase = 4;
        }
        break;
    case 4:
        if (StageEvent_IsTrackEmpty(actor_obj, 0))
            StageStateMachine_QueueDefault(host_obj);
        break;
    }
}

#ifdef __cplusplus
}
#endif
