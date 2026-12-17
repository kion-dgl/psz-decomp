// FUN_overlay_23__0219acf4 - readable. matched: src/ov023/FUN_overlay_23__0219acf4.c
/* Execute Mother fade-out, teleport to destination, and reappearance. */
#define OV_SELF_0219ACF4
#include "psz_ov023.h"

void EnemyTower_MotherWarpUpdate(unsigned char *state_obj)
{
    EnemyTowerVec3 warp_pos, aim_diff;
    unsigned char *actor_obj = OV023_U8_PTR_AT(state_obj, 4);
    unsigned char *host_obj = OV023_U8_PTR_AT(state_obj, 8);
    unsigned char *local_player;
    int step_dt = G8EnemyActor_GetSpeed(actor_obj);
    int *warp_params = OV_PTR(int *, host_obj + 144);
    unsigned short aim_yaw;

    switch (OV_S32_AT(state_obj, 12)) {
    case 0:
        if (OV023_IS_NZ(StageEvent_IsTrackEmpty(actor_obj, 0))) {
            ModelPartList_SetPartVisible(actor_obj, 0, 0);
            G9EnemyPart_SetHitFlag(actor_obj, 0, 0);
            StageActor_LockFxBit(actor_obj, 1);
            StageActor_ClearStateFlagBit3(actor_obj);
            OV_S32_AT(state_obj, 12) = 1;
            OV_S32_AT(state_obj, 16) = g_EnemyTower_ZeroFx;
            OV_S32_AT(state_obj, 20) = warp_params[2];
        }
        break;
    case 1: {
        int elapsed = OV_S32_AT(state_obj, 16) + step_dt;
        int is_ready;
        OV_S32_AT(state_obj, 16) = elapsed;
        is_ready = !(elapsed < OV_S32_AT(state_obj, 20));
        if (OV023_IS_NZ(is_ready)) {
            StageEvent_StartTrack(actor_obj, 0, 14, ENEMY_TOWER_FX_ONE, 0);
            ModelPartList_SetPartVisible(actor_obj, 0, 1);
            G9EnemyPart_SetHitFlag(actor_obj, 0, 1);
            StageActor_UnlockFxBit(actor_obj, 1);
            StageActor_SetStateFlagBit3(actor_obj);
            warp_pos.x = warp_params[0];
            warp_pos.y = 0;
            warp_pos.z = warp_params[1];
            OV023_VEC3_AT(actor_obj, 56) = warp_pos;
            local_player = g_EnemyTower_LocalPlayerPtr;
            aim_yaw = 0;
            if (local_player) {
                const EnemyTowerVec3 *actor_pos = OV_PTR(const EnemyTowerVec3 *, actor_obj + 56);
                const EnemyTowerVec3 *player_pos = OV_PTR(const EnemyTowerVec3 *, local_player + 156);
                int diff_z = player_pos->z - actor_pos->z;
                int diff_y = player_pos->y - actor_pos->y;
                int diff_x = player_pos->x - actor_pos->x;
                aim_diff.x = diff_x;
                aim_diff.y = diff_y;
                aim_diff.z = diff_z;
                aim_diff.y = 0;
                if (aim_diff.x || aim_diff.y || aim_diff.z)
                    StageVec3_NormalizeHw(&aim_diff, &aim_diff);
                aim_yaw = FX_AcosIdx(aim_diff.z);
                if (aim_diff.x < 0)
                    aim_yaw = OV_U16(0x10000 - aim_yaw);
            }
            OV_U16_AT(actor_obj, 68) = aim_yaw;
            OV_S32_AT(state_obj, 12) = 2;
        }
        break;
    }
    case 2:
        if (OV023_IS_NZ(StageEvent_IsTrackEmpty(actor_obj, 0))) {
            StageEvent_StartTrack(actor_obj, 0, 1, ENEMY_TOWER_FX_ONE, 0);
            StageStateMachine_QueueDefault(host_obj);
        }
        break;
    }
}
