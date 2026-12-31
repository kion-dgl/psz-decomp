// FUN_overlay_19__0219c9cc - readable. matched: src/ov019/FUN_overlay_19__0219c9cc.c
/* Spawn Dark Falz's mega-beam laser projectile extending forward from its mouth joint. */
#define OV_SELF_0219C9CC
#include "psz_ov019.h"

#pragma opt_propagation off

void BossDarkFalz_MegaBeamFireLaser(unsigned char *state)
{
    unsigned char *actor = OV_PTR_AT(unsigned char *, state, 4);
    unsigned short yaw_angle = OV_U16_AT(actor, 0x44);
    BossDarkFalzVec3 boss_pos = OV_PTR_AT(const BossDarkFalzVec3, actor, 0x38);
    BossDarkFalzVec3 beam_offset;
    BossDarkFalzBeamDesc beam_desc;
    BossDarkFalzVec3 aim_dir, unit_fwd, end_pos, heavy_scale;
    int range_fx = g_BossDarkFalz_MegaBeamRange;
    long long rx, ry, rz;
    void *beam_obj;

    unit_fwd.x = 0;
    unit_fwd.y = 0;
    unit_fwd.z = DF_FX_ONE;
    aim_dir = unit_fwd;
    Math_RotateVecY(&aim_dir, yaw_angle);
    rx = OV_S64(aim_dir.x) * range_fx;
    ry = OV_S64(aim_dir.y) * range_fx;
    rz = OV_S64(aim_dir.z) * range_fx;
    vec3_set(&beam_offset, OV_S32((rx + DF_FX_HALF) >> 12),
             OV_S32((ry + DF_FX_HALF) >> 12),
             OV_S32((rz + DF_FX_HALF) >> 12));
    beam_desc.duration_fx = 0;
    vec3_set(&beam_desc.start_pos, 0, 0, 0);
    vec3_set(&beam_desc.end_pos, 0, 0, 0);
    vec3_set(&beam_desc.scale, DF_FX_ONE, DF_FX_ONE, DF_FX_ONE);
    beam_desc.collider_kind = -1;
    beam_desc.use_mega_fx = 0;
    beam_desc.has_muzzle_fx = 0;
    beam_desc.track_mouth_pos = 0;
    beam_desc.track_mouth_yaw = 0;
    beam_desc.is_heavy_variant = 0;
    beam_desc.duration_fx = 0x46000;
    vec3_set(&end_pos, boss_pos.x + beam_offset.x, boss_pos.y + beam_offset.y, boss_pos.z + beam_offset.z);
    beam_desc.end_pos = end_pos;
    beam_desc.collider_kind = 3;
    beam_desc.track_mouth_pos = 1;
    beam_desc.has_muzzle_fx = 1;
    beam_desc.track_mouth_yaw = 1;
    if (OV_S32_AT(state, 0x10) == 1) {
        heavy_scale.x = 0x2000;
        heavy_scale.y = 0x2000;
        beam_desc.is_heavy_variant = 1;
        beam_desc.use_mega_fx = 1;
        heavy_scale.z = DF_FX_ONE;
        beam_desc.scale = heavy_scale;
    } else
        beam_desc.end_pos.y = 0x2000;
    if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        beam_obj = psz_new(0x7c);
        if (beam_obj)
            beam_obj = BossDarkFalz_BeamCtor(beam_obj, &beam_desc);
        BossDarkFalz_AddSubObj(actor, beam_obj);
    }
}
