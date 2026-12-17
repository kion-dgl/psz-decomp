// FUN_overlay_23__0219af6c - readable. matched: src/ov023/FUN_overlay_23__0219af6c.c
/* Compute starting and delta yaw angles toward the local player. */
#define OV_SELF_0219AF6C
#include "psz_ov023.h"

void EnemyTower_MotherSpinAimTarget(unsigned char *state_obj)
{
    unsigned char *actor_obj = OV023_U8_PTR_AT(state_obj, 4);
    unsigned char *local_player;
    EnemyTowerVec3 aim_diff;
    unsigned short aim_yaw;

    OV_S32_AT(state_obj, 24) = g_EnemyTower_ZeroFx;
    OV_U16_AT(state_obj, 20) = OV_U16_AT(actor_obj, 68);
    local_player = g_EnemyTower_LocalPlayerPtr;
    if (local_player) {
        const EnemyTowerVec3 *actor_pos = OV_PTR(const EnemyTowerVec3 *, actor_obj + 56);
        const EnemyTowerVec3 *player_pos = OV_PTR(const EnemyTowerVec3 *, local_player + 156);
        int diff_x = player_pos->x - actor_pos->x;
        int diff_z = player_pos->z - actor_pos->z;
        int diff_y = player_pos->y - actor_pos->y;
        aim_diff.x = diff_x;
        aim_diff.y = diff_y;
        aim_diff.z = diff_z;
        aim_diff.y = 0;
        if (aim_diff.x || aim_diff.y || aim_diff.z)
            StageVec3_NormalizeHw(&aim_diff, &aim_diff);
        aim_yaw = FX_AcosIdx(aim_diff.z);
        if (aim_diff.x < 0)
            aim_yaw = OV_U16(0x10000 - aim_yaw);
        OV_U16_AT(state_obj, 22) = aim_yaw;
    } else
        OV_U16_AT(state_obj, 22) = OV_U16_AT(state_obj, 20);
}
