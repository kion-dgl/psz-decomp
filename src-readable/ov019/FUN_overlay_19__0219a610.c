// FUN_overlay_19__0219a610 - readable. matched: src/ov019/FUN_overlay_19__0219a610.c
/* Fade Dark Falz's ground shadow aura in or out and scale it inversely with boss joint 14 altitude. */
#define OV_SELF_0219A610
#include "psz_ov019.h"

void BossDarkFalz_ShadowAuraUpdate(unsigned char *aura, unsigned char *actor)
{
    BossDarkFalzVec3 joint_pos;
    BossDarkFalzMat43 joint_mtx;
    BossDarkFalzMat33 joint_rot;
    BossDarkFalzVec3 local_pos, aura_scale, world_pos;
    int height_scale, final_scale, ratio_fx, height_sum, aura_state;
    void *model;
    unsigned char *fx_node;

    if (OV_S32_AT(aura, 0x30) == -1)
        OV_S32_AT(aura, 0x30) = FieldPropMgr_SpawnActor(actor, 0, 1, 0);

    aura_state = OV_S32_AT(aura, 0x24);
    if (aura_state == 0)
        OV_S32_AT(aura, 0x24) = 1;
    else if (aura_state == 1) {
        int alpha_fx = OV_S32_AT(aura, 0x34) + g_BossDarkFalz_TuningTable[19];
        OV_S32_AT(aura, 0x34) = alpha_fx;
        if (alpha_fx >= DF_FX_ONE)
            alpha_fx = DF_FX_ONE;
        OV_S32_AT(aura, 0x34) = alpha_fx;
    } else if (aura_state == 2) {
        int alpha_fx = OV_S32_AT(aura, 0x34) - g_BossDarkFalz_TuningTable[19];
        OV_S32_AT(aura, 0x34) = alpha_fx;
        if (alpha_fx <= 0)
            alpha_fx = 0;
        OV_S32_AT(aura, 0x34) = alpha_fx;
        if (alpha_fx <= 0)
            OV_S32_AT(aura, 0x1c) = 1;
    }

    height_scale = *g_BossDarkFalz_ZeroFxArr;
    joint_pos.x = 0;
    joint_pos.z = 0;
    joint_pos.y = DF_FX_ONE;

    model = G9Actor_GetModelSlot(actor, 0);
    if (model) {
        if (G10_ModelGetJointTransform(model, 0xe, &joint_mtx, &joint_rot) == 0)
            return;
        FbMem_ZeroBytes(&local_pos, 0xc);
        NITRO_V4_MtxMultVec43(&local_pos, &joint_mtx, &local_pos);
        vec3_copy(&world_pos, &local_pos);
        joint_pos = world_pos;
        if (joint_pos.y < 0)
            joint_pos.y = 0;
    }

    height_sum = g_BossDarkFalz_TuningTable[18] + joint_pos.y;
    Fx32_DivPtr(&ratio_fx, &g_BossDarkFalz_ShadowScaleNum, &height_sum);
    height_scale = ratio_fx;

    fx_node = OV_U8PTR(HandleTable_ResolveObject(actor, OV_S32_AT(aura, 0x30)));
    if (fx_node) {
        OV_PTR_AT(BossDarkFalzVec3, aura, 0xc) = OV_PTR_AT(const BossDarkFalzVec3, actor, 0x38);
        OV_S32_AT(aura, 0x10) = 0;
        OV_U16_AT(aura, 0x18) = OV_U16_AT(actor, 0x44);
        Fx32_MulToDst(&final_scale, OV_OFF_T(const int, aura, 0x34), &height_scale);
        aura_scale.x = final_scale;
        aura_scale.y = 0x1800;
        aura_scale.z = final_scale;
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(const BossDarkFalzVec3, aura, 0xc);
        OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = aura_scale;
    }
}
