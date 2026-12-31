// FUN_overlay_23__0219a990 - readable. matched: src/ov023/FUN_overlay_23__0219a990.c
/* Aim the Mother turn-sweep attack toward the current target. */
#define OV_SELF_0219A990
#include "psz_ov023.h"

void EnemyTower_MotherSweepEnter(int *state_obj)
{
    EnemyTowerVec3 tgt_pos;
    EnemyTowerVec3 dir_vec;
    char *ai_host = OV_PTR(char *, state_obj[2]);
    int *actor_obj = OV_PTR(int *, state_obj[1]);
    unsigned int aim_yaw;
    int is_pos;
    int *cmd_words;

    if (EnemyTower_MotherAiGetTargetPos(ai_host, &tgt_pos)) {
        G10_Vec3Sub(&dir_vec, &tgt_pos, actor_obj + 14);
        dir_vec.y = 0;
        G8Vec3_NormalizeInPlace(&dir_vec);
        aim_yaw = FX_AcosIdx(dir_vec.z);
        if (dir_vec.x < 0)
            aim_yaw = OV_U16(65536 - aim_yaw);
        *OV_PTR(unsigned short *, state_obj + 3) = aim_yaw;
    } else
        *OV_PTR(unsigned short *, state_obj + 3) = 0;
    cmd_words = OV_PTR(int *, ai_host + 244);
    state_obj[4] = cmd_words[1];
    state_obj[5] = g_EnemyTower_ZeroFx;
    state_obj[6] = cmd_words[0];
    *OV_PTR(unsigned short *, state_obj + 7) = 0x38e;
    state_obj[8] = 0;
    is_pos = !(state_obj[6] <= g_EnemyTower_ZeroFx);
    if (OV023_IS_NZ(is_pos))
        state_obj[8] |= 1;
}
