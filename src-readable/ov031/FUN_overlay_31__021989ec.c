// FUN_overlay_31__021989ec - readable. matched: src/ov031/FUN_overlay_31__021989ec.c
/* Linearly interpolate the orb position between its home offset and target point. */
#define OV_SELF_021989EC
#include "psz_ov031.h"

void BossMother_OrbPartLerpPos(BossMotherVec3 *out_pos, BossMotherOrbPart *orb, int elapsed, int duration)
{
    BossMotherVec3 origin, diff;
    int ratio, num_fx, den_fx;
    const int *den_ptr;

    BossMother_OrbPartCalcHomePos(&origin, orb);
    vec3_set(&diff,
        OV_U32(orb->target_pos.x) - OV_U32(origin.x),
        OV_U32(orb->target_pos.y) - OV_U32(origin.y),
        OV_U32(orb->target_pos.z) - OV_U32(origin.z));
    den_fx = OV031_INT_TO_FX_F(duration);
    den_ptr = &den_fx;
    num_fx = OV031_INT_TO_FX_F(elapsed);
    Fx32_DivPtr(&ratio, &num_fx, den_ptr);
    diff.x = OV031_FX_MUL_I(diff.x, ratio);
    diff.y = OV031_FX_MUL_I(diff.y, ratio);
    diff.z = OV031_FX_MUL_I(diff.z, ratio);
    vec3_set(out_pos,
        OV_U32(origin.x) + OV_U32(diff.x),
        OV_U32(origin.y) + OV_U32(diff.y),
        OV_U32(origin.z) + OV_U32(diff.z));
}
