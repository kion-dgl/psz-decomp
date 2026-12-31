// FUN_overlay_19__0219bc10 - readable. matched: src/ov019/FUN_overlay_19__0219bc10.c
/* Fire Dark Falz's mouth laser beam at the targeted perimeter crystal (or straight ahead as fallback). */
#define OV_SELF_0219BC10
#include "psz_ov019.h"

void BossDarkFalz_CrystalLaserFireBeam(char *state)
{
    char *actor = OV_PTR_AT(char *, state, 4);
    char *target_crystal;
    BossDarkFalzBeamDesc beam_desc;
    BossDarkFalzVec3 unit_fwd, end_pos, scaled_fwd, rot_fwd;
    void *beam_obj;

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

    beam_desc.duration_fx = 204800;
    beam_desc.track_mouth_yaw = 1;
    beam_desc.has_muzzle_fx = 1;
    beam_desc.collider_kind = 3;

    target_crystal = OV_CPTR(BossDarkFalz_FindCrystalBySlot(actor, OV_S32_AT(state, 16)));
    if (target_crystal)
        beam_desc.end_pos = OV_PTR_AT(BossDarkFalzVec3, target_crystal, 12);
    else {
        unsigned short yaw_angle;
        BossDarkFalzVec3 *actor_pos;
        long long sx, sy, sz;

        unit_fwd.x = 0;
        unit_fwd.y = 0;
        unit_fwd.z = DF_FX_ONE;
        yaw_angle = OV_U16_AT(actor, 0x44);
        actor_pos = OV_OFF_T(BossDarkFalzVec3, actor, 0x38);
        rot_fwd = unit_fwd;
        Math_RotateVecY(&rot_fwd, yaw_angle);
        sx = OV_S64(rot_fwd.x) * 102400;
        sy = OV_S64(rot_fwd.y) * 102400;
        sz = OV_S64(rot_fwd.z) * 102400;
        vec3_set(&scaled_fwd, OV_S32((sx + DF_FX_HALF) >> 12),
                 OV_S32((sy + DF_FX_HALF) >> 12),
                 OV_S32((sz + DF_FX_HALF) >> 12));
        vec3_set(&end_pos, scaled_fwd.x + OV_S32_AT(actor, 0x38),
                 scaled_fwd.y + actor_pos->y,
                 scaled_fwd.z + actor_pos->z);
        beam_desc.end_pos = end_pos;
        beam_desc.track_mouth_pos = 1;
    }
    if (BossDarkFalz_HasFreeSubObjSlot(actor) == 1) {
        beam_obj = psz_new(124);
        if (beam_obj)
            beam_obj = BossDarkFalz_BeamCtor(beam_obj, &beam_desc);
        BossDarkFalz_AddSubObj(actor, beam_obj);
    }
}
