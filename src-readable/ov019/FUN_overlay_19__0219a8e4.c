// FUN_overlay_19__0219a8e4 - readable. matched: src/ov019/FUN_overlay_19__0219a8e4.c
/* Move a perimeter crystal to its arena ring anchor, scale it in/out, and fire a cross-arena beam to the opposite crystal when triggered. */
#define OV_SELF_0219A8E4
#include "psz_ov019.h"

void BossDarkFalz_CrystalUpdate(char *crystal, char *actor)
{
    BossDarkFalzVec3 radial_pos, snap_pos, target_pos;
    int beam_desc[16];
    BossDarkFalzVec3 unit_fwd, zero_vel, scale_grow, scale_shrink, fallback_pos, beam_scale, step_vel;
    OvVs32 radial_len;
    int speed_step, over_radius;

    speed_step = G8EnemyActor_GetSpeed(actor);
    CurveVec3_ScaleFx32(&step_vel, OV_OFF_PTR(crystal, 0x40), &speed_step);
    G10_Vec3AddInPlace(OV_OFF_PTR(crystal, 0xc), &step_vel);

    radial_pos = OV_PTR_AT(BossDarkFalzVec3, crystal, 0xc);
    radial_pos.y = g_BossDarkFalz_ZeroFx;
    G10_Vec3Length(OV_PTR(int *, &radial_len), &radial_pos);
    over_radius = (radial_len > g_BossDarkFalz_TuningTable[14]);
    if (over_radius) {
        unit_fwd.x = 0;
        unit_fwd.y = 0;
        unit_fwd.z = DF_FX_ONE;
        CurveVec3_ScaleFx32(&snap_pos, &unit_fwd, &g_BossDarkFalz_CrystalRingRadius);
        Math_RotateVecY(&snap_pos, OV_U16_AT(crystal, 0x18));
        snap_pos.y = g_BossDarkFalz_TuningTable[12];
        OV_PTR_AT(BossDarkFalzVec3, crystal, 0xc) = snap_pos;
        zero_vel.x = 0;
        zero_vel.y = 0;
        zero_vel.z = 0;
        OV_PTR_AT(BossDarkFalzVec3, crystal, 0x40) = zero_vel;
    }

    switch (OV_U32_AT(crystal, 0x24)) {
    case 1: {
        int next_scale = g_BossDarkFalz_TuningTable[13] + OV_S32_AT(crystal, 0x34);
        if (next_scale >= DF_FX_ONE)
            next_scale = DF_FX_ONE;
        scale_grow.x = next_scale;
        scale_grow.y = next_scale;
        scale_grow.z = next_scale;
        OV_PTR_AT(BossDarkFalzVec3, crystal, 0x34) = scale_grow;
        break;
    }
    case 4: {
        int next_scale = OV_S32_AT(crystal, 0x34) - g_BossDarkFalz_TuningTable[13];
        if (next_scale >= DF_FX_ONE)
            next_scale = DF_FX_ONE;
        scale_shrink.x = next_scale;
        scale_shrink.y = next_scale;
        scale_shrink.z = next_scale;
        OV_PTR_AT(BossDarkFalzVec3, crystal, 0x34) = scale_shrink;
        if (next_scale <= 0)
            OV_S32_AT(crystal, 0x1c) = 1;
        break;
    }
    case 2:
        if (OV_S32_AT(crystal, 0x20) >= OV_S32_AT(crystal, 0x4c)) {
            void *opposite = BossDarkFalz_FindSubObjByHandle(actor, (OV_S32_AT(crystal, 0x28) + 4) % DF_CRYSTAL_RING_COUNT);
            if (opposite)
                target_pos = OV_PTR_AT(BossDarkFalzVec3, opposite, 0xc);
            else {
                fallback_pos = OV_PTR_AT(BossDarkFalzVec3, crystal, 0xc);
                Math_RotateVecY(&fallback_pos, DF_YAW_HALF_TURN);
                target_pos = fallback_pos;
            }
            BossDarkFalz_BeamDescInit(beam_desc);
            beam_desc[0] = g_BossDarkFalz_TuningTable[11];
            OV_PTR_AT(BossDarkFalzVec3, beam_desc, 0x10) = target_pos;
            beam_desc[13] = 1;
            OV_PTR_AT(BossDarkFalzVec3, beam_desc, 4) = OV_PTR_AT(BossDarkFalzVec3, crystal, 0xc);
            beam_desc[10] = 3;
            beam_scale.x = DF_FX_HALF;
            beam_scale.y = DF_FX_HALF;
            beam_scale.z = DF_FX_ONE;
            OV_PTR_AT(BossDarkFalzVec3, beam_desc, 0x1c) = beam_scale;
            if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
                void *beam_obj = psz_new(0x7c);
                if (beam_obj)
                    beam_obj = BossDarkFalz_BeamCtor(beam_obj, beam_desc);
                BossDarkFalz_AddSubObj(actor, beam_obj);
            }
            StageAudio_PlayCueAtPos(actor, 0x1d, 4, OV_OFF_PTR(crystal, 0xc), 1);
            OV_S32_AT(crystal, 0x20) = 0;
            OV_S32_AT(crystal, 0x4c) = g_BossDarkFalz_TuningTable[11];
            OV_S32_AT(crystal, 0x24) = 3;
        }
        break;
    case 3:
        if (OV_S32_AT(crystal, 0x20) >= OV_S32_AT(crystal, 0x4c))
            OV_S32_AT(crystal, 0x24) = 4;
        break;
    }

    OV_S32_AT(crystal, 0x20) += G8EnemyActor_GetSpeed(actor);
    if (OV_S32_AT(crystal, 0x30) == -1)
        OV_S32_AT(crystal, 0x30) = FieldPropMgr_SpawnActor(actor, 4, 1, 0);
    {
        char *fx_node = OV_CPTR(HandleTable_ResolveObject(actor, OV_S32_AT(crystal, 0x30)));
        if (fx_node) {
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x5c) = OV_PTR_AT(BossDarkFalzVec3, crystal, 0xc);
            OV_PTR_AT(BossDarkFalzVec3, fx_node, 0x50) = OV_PTR_AT(BossDarkFalzVec3, crystal, 0x34);
            DF_VOLATILE_U32_AT(fx_node, 0xe4) |= 0x10000;
            DF_VOLATILE_U32_AT(fx_node, 0xe4) |= 0x20000;
            DF_VOLATILE_U32_AT(fx_node, 0xe4) &= ~1u;
        }
    }
    if (OV_S32_AT(actor, 0x184) == 0)
        OV_S32_AT(crystal, 0x24) = 4;
}
