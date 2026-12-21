// FUN_overlay_19__021993dc - readable. matched: src/ov019/FUN_overlay_19__021993dc.c
/* Update a Dark Falz laser beam, tracking the boss mouth joint if configured, growing/fading visuals, and sizing its box hitbox. */
#define OV_SELF_021993DC
#include "psz_ov019.h"

void BossDarkFalz_BeamUpdate(void *beam, void *actor)
{
    if (OV_S32_AT(beam, 0x20) <= OV_S32_AT(beam, 0x3c)) {
        BossDarkFalzVec3 start_pt, end_pt, beam_scale, muzzle_scale;
        BossDarkFalzMat43 joint_mtx;
        BossDarkFalzMat33 joint_rot;
        BossDarkFalzVec3 local_origin, bone_axis, copy_axis, raw_offset;
        BossDarkFalzVec3 span_vec2, horiz_span, box_center, copy_start;
        BossDarkFalzVec3 adj_end, span_vec1, tmp_scale, tmp_muzzle, unused_scale, rot_half, half_vec;
        OvVs32 reach_fx;
        int fade_fx, box_depth, box_width, elapsed_copy;
        int sx, bx, sy, by, sz, bz, unit_one, z_copy, x_copy, span_len;
        unsigned short beam_pitch, beam_yaw;

        start_pt = OV_PTR_AT(BossDarkFalzVec3, beam, 0x40);
        end_pt = OV_PTR_AT(BossDarkFalzVec3, beam, 0x4c);
        if (OV_S32_AT(beam, 0x74) == 1 || OV_S32_AT(beam, 0x78) == 1) {
            void *model = G9Actor_GetModelSlot(actor, 0);
            if (!model || !G10_ModelGetJointTransform(model, 1, &joint_mtx, &joint_rot))
                return;
            FbMem_ZeroBytes(&local_origin, 12);
            NITRO_V4_MtxMultVec43(&local_origin, &joint_mtx, &local_origin);
            bone_axis = g_BossDarkFalz_BeamAxisUnit;
            FbMtx33_MultVec(&bone_axis, &joint_rot, &bone_axis);
            if (OV_S32_AT(beam, 0x74) == 1) {
                vec3_copy(&copy_start, &local_origin);
                start_pt = copy_start;
            }
            if (OV_S32_AT(beam, 0x78) == 1) {
                unsigned short bone_yaw, old_yaw;
                vec3_copy(&copy_axis, &bone_axis);
                bone_yaw = AT1_FX_Atan2Idx(copy_axis.x, copy_axis.z);
                G10_Vec3Sub(&raw_offset, OV_OFF_PTR(beam, 0x4c), OV_OFF_PTR(beam, 0x40));
                old_yaw = AT1_FX_Atan2Idx(raw_offset.x, raw_offset.z);
                Math_RotateVecY(&raw_offset, OV_U16(DF_YAW_FULL_TURN - old_yaw));
                Math_RotateVecY(&raw_offset, bone_yaw);
                G10_Vec3Add(&adj_end, &start_pt, &raw_offset);
                end_pt = adj_end;
            }
        }
        G10_Vec3Sub(&span_vec1, &end_pt, &start_pt);
        span_len = VecFx32_LengthV5(&span_vec1);
        elapsed_copy = OV_S32_AT(beam, 0x20);
        Fx32_MulToDst(OV_PTR(int *, &reach_fx), &elapsed_copy, &g_BossDarkFalz_BeamTravelSpeed);
        {
            int clamped = (reach_fx >= span_len);
            if (clamped)
                reach_fx = span_len;
        }
        fade_fx = DF_FX_ONE;
        if (10 * OV_S32_AT(beam, 0x20) > 9 * OV_S32_AT(beam, 0x3c)) {
            fade_fx = (40960 * (OV_S32_AT(beam, 0x3c) - OV_S32_AT(beam, 0x20))) / OV_S32_AT(beam, 0x3c);
            {
                int above_zero = (fade_fx > DF_VOLATILE_S32(g_BossDarkFalz_ZeroFx));
                fade_fx = DF_COND_SELECT_PTR(above_zero, fade_fx, g_BossDarkFalz_ZeroFx);
            }
        }
        bz = OV_S32_AT(beam, 0x60);
        by = OV_S32_AT(beam, 0x5c);
        bx = OV_S32_AT(beam, 0x58);
        Fx32_MulToDst(&sx, &fade_fx, &bx);
        Fx32_MulToDst(&sy, &fade_fx, &by);
        Fx32_MulToDst(&sz, OV_PTR(int *, &reach_fx), &bz);
        Vec3_CopyFromPtrs(&tmp_scale, &sx, &sy, &sz);
        beam_scale = tmp_scale;

        G10_Vec3Sub(&span_vec2, &end_pt, &start_pt);
        beam_yaw = AT1_FX_Atan2Idx(span_vec2.x, span_vec2.z);
        horiz_span = span_vec2;
        horiz_span.y = g_BossDarkFalz_ZeroFx;
        span_len = VecFx32_LengthV5(&horiz_span);
        beam_pitch = OV_U16(DF_YAW_FULL_TURN - AT1_FX_Atan2Idx(span_vec2.y, span_len));
        unit_one = DF_FX_ONE;
        Vec3_CopyFromPtrs(&tmp_muzzle, &fade_fx, &fade_fx, &unit_one);
        muzzle_scale = tmp_muzzle;
        Vec3_CopyFromPtrs(&unused_scale, &fade_fx, &fade_fx, &fade_fx);

        if (OV_S32_AT(beam, 0x30) == -1) {
            int fx_id = 3;
            if (OV_S32_AT(beam, 0x68) == 0)
                fx_id = 16;
            OV_S32_AT(beam, 0x30) = FieldPropMgr_SpawnActor(actor, fx_id, 1, 0);
        }
        {
            void *fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(beam, 0x30));
            if (fx_node) {
                OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = start_pt;
                OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = beam_scale;
                OV_U16_AT(fx_node, 0x6a) = beam_yaw;
                EffectNode_RefreshTransform(fx_node);
                OV_U16_AT(fx_node, 0x68) = beam_pitch;
                EffectNode_RefreshTransform(fx_node);
            }
        }
        if (OV_S32_AT(beam, 0x6c) == 1) {
            if (OV_S32_AT(beam, 0x34) == -1) {
                int muzzle_id = 9;
                if (OV_S32_AT(beam, 0x68) == 0)
                    muzzle_id = 10;
                OV_S32_AT(beam, 0x34) = FieldPropMgr_SpawnActor(actor, muzzle_id, 1, 0);
            }
            {
                void *fx_node = HandleTable_ResolveObject(actor, OV_S32_AT(beam, 0x34));
                if (fx_node) {
                    OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = start_pt;
                    OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = muzzle_scale;
                    OV_U16_AT(fx_node, 0x6a) = beam_yaw;
                    EffectNode_RefreshTransform(fx_node);
                    OV_U16_AT(fx_node, 0x68) = beam_pitch;
                    EffectNode_RefreshTransform(fx_node);
                }
            }
        }
        if (OV_S32_AT(beam, 0x64) != -1) {
            if (OV_S32_AT(beam, 0x38) == g_BossDarkFalz_InvalidCollider)
                OV_S32_AT(beam, 0x38) = EffectPool_AllocSlot(actor, OV_S32_AT(beam, 0x64), 0, 0);
            z_copy = beam_scale.z;
            Fx32_MulToDst(&box_depth, &g_BossDarkFalz_BeamDepthScale, &z_copy);
            x_copy = beam_scale.x;
            Fx32_MulToDst(&box_width, &g_BossDarkFalz_BeamWidthScale, &x_copy);
            half_vec.x = 0;
            half_vec.y = 0;
            half_vec.z = box_depth / 2;
            rot_half = half_vec;
            Math_RotateVecY(&rot_half, beam_yaw);
            G10_Vec3Add(&box_center, &start_pt, &rot_half);
            ColliderPool_SetSlotPos(actor, OV_S32_AT(beam, 0x38), &box_center);
            ColliderPool_SetSlotModeOne(actor, OV_S32_AT(beam, 0x38), box_width, box_depth, beam_yaw);
        }
    } else
        OV_S32_AT(beam, 0x1c) = 1;
    OV_S32_AT(beam, 0x20) += G8EnemyActor_GetSpeed(actor);
}
