// FUN_overlay_23__0219b0cc - readable. matched: src/ov023/FUN_overlay_23__0219b0cc.c
/* Start the Mother dash-lunge track and aim toward the target. */
#define OV_SELF_0219B0CC
#define OV023_ARM_0205CC08
#include "psz_ov023.h"

void EnemyTower_MotherLungeEnter(char *state_obj)
{
    char *actor_obj = OV023_CHAR_PTR_AT(state_obj, 4);
    char *host_obj = OV023_CHAR_PTR_AT(state_obj, 8);
    EnemyTowerVec3 *actor_pos;
    EnemyTowerVec3 tgt_pos, dir_vec, offset_vec, dest_pos;
    unsigned short aim_yaw;
    int trig_idx;

    StageEvent_StartTrack(actor_obj, 0, 4, ENEMY_TOWER_FX_ONE, 0);
    OV_S32_AT(state_obj, 12) = 0;
    OV_S32_AT(state_obj, 16) = OV_S32_AT(host_obj, 100);
    actor_pos = OV023_VEC3_PTR(actor_obj, 56);
    aim_yaw = OV_U16_AT(actor_obj, 68);
    OV023_VEC3_AT(state_obj, 20) = *actor_pos;
    OV_U16_AT(state_obj, 32) = aim_yaw;

    if (EnemyTower_MotherAiGetTargetPos(host_obj, &tgt_pos)) {
        G10_Vec3Sub(&dir_vec, &tgt_pos, actor_pos);
        dir_vec.y = 0;
        G8Vec3_NormalizeInPlace(&dir_vec);
        aim_yaw = FX_AcosIdx(dir_vec.z);
        if (dir_vec.x < 0)
            aim_yaw = OV_U16(0x10000 - aim_yaw);
        aim_yaw = OV_U16(aim_yaw + (FieldRand_Mod(0x8000) - 0x4000));
        OV_U16_AT(state_obj, 48) = aim_yaw;
        trig_idx = OV023_SINCOS_IDX(OV_U16(aim_yaw + 32768));
        offset_vec.x = g_EnemyTower_SinCosTable[trig_idx];
        offset_vec.y = 0;
        offset_vec.z = g_EnemyTower_SinCosTable[trig_idx + 1];
        CurveSpline_ScaleVec3InPlace(&offset_vec, &g_EnemyTower_MotherLungeParam0);
        G10_Vec3Add(&dest_pos, &tgt_pos, &offset_vec);
        OV023_VEC3_AT(state_obj, 36) = dest_pos;
        OV_S32_AT(state_obj, 52) = g_EnemyTower_MotherLungeParamsArr[2];
        OV_S32_AT(state_obj, 56) = g_EnemyTower_ZeroFx;
    } else {
        OV023_VEC3_AT(state_obj, 36) = OV023_VEC3_AT(state_obj, 20);
        OV_U16_AT(state_obj, 48) = OV_U16_AT(state_obj, 32);
        OV_S32_AT(state_obj, 52) = g_EnemyTower_MotherLungeParamsArr[2];
        OV_S32_AT(state_obj, 56) = g_EnemyTower_ZeroFx;
    }
}
