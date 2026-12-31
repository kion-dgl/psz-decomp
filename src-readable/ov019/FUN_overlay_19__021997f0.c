// FUN_overlay_19__021997f0 - readable. matched: src/ov019/FUN_overlay_19__021997f0.c
/* Anchor a charge-orb effect to Dark Falz joint 1 and scale it linearly over the charge duration. */
#define OV_SELF_021997F0
#define OV019_ARM_FBMEM_ZERO
#define OV019_ARM_MTX_MULT43
#include "psz_ov019.h"

void BossDarkFalz_ChargeOrbUpdate(void *charge_orb, void *actor)
{
    void *model, *fx_node;
    BossDarkFalzVec3 world_pos;
    int joint_mtx[12], joint_rot[9];
    BossDarkFalzVec3 local_origin, orb_scale, conv_pos;
    BossDarkFalzProjRequest proj_req;
    int handle_slot, idx, scale_fx, speed_step;

    model = G9Actor_GetModelSlot(actor, 0);
    if (!model || !G10_ModelGetJointTransform(model, 1, joint_mtx, joint_rot))
        return;
    FbMem_ZeroBytes(&local_origin, 12);
    NITRO_V4_MtxMultVec43(&local_origin, joint_mtx, &local_origin);
    vec3_copy(&conv_pos, &local_origin);
    world_pos = conv_pos;
    if (OV_S32_AT(charge_orb, 0x20) <= OV_S32_AT(charge_orb, 0x34)) {
        if (OV_S32_AT(charge_orb, 0x30) == -1) {
            if (OV_S32_AT(charge_orb, 0x38) == 1) {
                handle_slot = HandleTable_FindFreeSlot(actor);
                if (handle_slot != -1) {
                    proj_req.slot_a = 0xffff;
                    proj_req.slot_b = 0xffff;
                    for (idx = 0; idx < 5; idx++)
                        proj_req.extra_slots[idx] = 0xffff;
                    proj_req.owner_tag = -1;
                    proj_req.target_tag = -1;
                    proj_req.speed_scale = DF_FX_ONE;
                    proj_req.flags = 0;
                    vec3_set(&proj_req.position, 0, 0, 0);
                    vec3_set(&proj_req.scale, DF_FX_ONE, DF_FX_ONE, DF_FX_ONE);
                    proj_req.rot_x = 0;
                    proj_req.rot_y = 0;
                    proj_req.rot_z = 0;
                    proj_req.rot_pad = 0;
                    proj_req.param_40 = -1;
                    proj_req.flags |= 2;
                    proj_req.param_44 = -1;
                    proj_req.param_48 = -1;
                    proj_req.param_4c = -1;
                    proj_req.param_50 = 0;
                    proj_req.actor_id = -1;
                    proj_req.param_5c = 0;
                    proj_req.param_60 = 0;
                    proj_req.effect_id = 149;
                    proj_req.actor_id = OV_S32_AT(actor, 0xc);
                    proj_req.effect_id = 144;
                    fx_node = G10_ProjSpawnObject(&proj_req, 0, 0);
                    if (fx_node)
                        OV_S32_AT(charge_orb, 0x30) = HandleTable_BindSlot(actor, fx_node, handle_slot, 0);
                }
            } else
                OV_S32_AT(charge_orb, 0x30) = FieldPropMgr_SpawnActor(actor, 2, 1, 0);
        }
        fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(charge_orb, 0x30));
        if (fx_node) {
            OV_S32_AT(fx_node, 0xe4) |= 2;
            OV_S32_AT(fx_node, 0xe4) |= 0x10000;
            OV_S32_AT(fx_node, 0xe4) |= 0x20000;
            OV_S32_AT(fx_node, 0xe4) |= 0x8000;
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = world_pos;
            scale_fx = (OV_S32_AT(charge_orb, 0x20) << 12) / OV_S32_AT(charge_orb, 0x34);
            if (OV_S32_AT(charge_orb, 0x38) == 1)
                scale_fx *= 3;
            if (scale_fx >= 0x14000)
                scale_fx = 0x14000;
            orb_scale.x = scale_fx;
            orb_scale.y = scale_fx;
            orb_scale.z = DF_FX_ONE;
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = orb_scale;
        }
    } else
        OV_S32_AT(charge_orb, 0x1c) = 1;
    speed_step = G8EnemyActor_GetSpeed(actor);
    OV_S32_AT(charge_orb, 0x20) += speed_step;
}
