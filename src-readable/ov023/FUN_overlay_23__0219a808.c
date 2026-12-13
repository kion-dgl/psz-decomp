// FUN_overlay_23__0219a808 - readable. matched: src/ov023/FUN_overlay_23__0219a808.c
/* Compute Mother orb spawn position and 3x3 orientation from a bone. */
#define OV_SELF_0219A808
#include "psz_ov023.h"

int EnemyTower_MotherOrbCalcBoneMtx(void *actor_obj, EnemyTowerVec3 *out_pos, EnemyTowerMtx33 *out_rot, int bone_idx)
{
    EnemyTowerMtx43 joint_mtx;
    EnemyTowerMtx33 joint_rot, combined_rot, rot_x, rot_y, rot_z;
    void *model_slot;
    int trig_idx;

    if ((g_EnemyTower_MotherOrbInitGuard[1] & 1) == 0) {
        g_EnemyTower_MotherOrbParams[6] = 0xcd5;
        g_EnemyTower_MotherOrbParams[7] = 0x257;
        g_EnemyTower_MotherOrbParams[8] = -28;
        g_EnemyTower_MotherOrbLocalOff1.x = 0xcd5;
        g_EnemyTower_MotherOrbLocalOff1.y = -0x257;
        g_EnemyTower_MotherOrbLocalOff1.z = -28;
        g_EnemyTower_MotherOrbLocalOff2.x = 0xcd5;
        g_EnemyTower_MotherOrbLocalOff2.y = 0x257;
        g_EnemyTower_MotherOrbLocalOff2.z = -28;
        g_EnemyTower_MotherOrbLocalOff3.x = 0xcd5;
        g_EnemyTower_MotherOrbLocalOff3.y = -0x257;
        g_EnemyTower_MotherOrbLocalOff3.z = -28;
        g_EnemyTower_MotherOrbInitGuard[1] |= 1;
    }
    model_slot = G9Actor_GetModelSlot(actor_obj, 0);
    if (model_slot) {
        if (G10_ModelGetJointTransform(model_slot, g_EnemyTower_MotherOrbBoneIds[bone_idx], &joint_mtx, &joint_rot)) {
            trig_idx = OV023_SINCOS_IDX_SHIFT(g_EnemyTower_MotherOrbRotOffsets[bone_idx].rx);
            FbMtx33_RotX(&rot_x, g_EnemyTower_SinCosTable[trig_idx], g_EnemyTower_SinCosTable[trig_idx + 1]);
            trig_idx = OV023_SINCOS_IDX_SHIFT(g_EnemyTower_MotherOrbRotOffsets[bone_idx].ry);
            G10_MtxRotY33(&rot_y, g_EnemyTower_SinCosTable[trig_idx], g_EnemyTower_SinCosTable[trig_idx + 1]);
            trig_idx = OV023_SINCOS_IDX_SHIFT(g_EnemyTower_MotherOrbRotOffsets[bone_idx].rz);
            G9Mtx_RotZ33(&rot_z, g_EnemyTower_SinCosTable[trig_idx], g_EnemyTower_SinCosTable[trig_idx + 1]);
            NITRO_V4_MtxIdentity33(&combined_rot);
            FbMtx33_Concat(&combined_rot, &rot_x, &combined_rot);
            FbMtx33_Concat(&combined_rot, &rot_z, &combined_rot);
            FbMtx33_Concat(&combined_rot, &rot_y, &combined_rot);
            FbMtx33_Concat(&combined_rot, &joint_rot, &combined_rot);
            *out_pos = g_EnemyTower_MotherOrbLocalOff0[bone_idx];
            FbMtx33_MultVec(out_pos, &combined_rot, out_pos);
            out_pos->x += joint_mtx.v[9];
            out_pos->y += joint_mtx.v[10];
            out_pos->z += joint_mtx.v[11];
            G10_MtxRotY33(out_rot, g_EnemyTower_SinCosTableCos[0], g_EnemyTower_SinCosTableCos[1]);
            FbMtx33_Concat(out_rot, &joint_rot, out_rot);
            return 1;
        }
    }
    return 0;
}
