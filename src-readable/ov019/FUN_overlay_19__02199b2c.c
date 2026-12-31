// FUN_overlay_19__02199b2c - readable. matched: src/ov019/FUN_overlay_19__02199b2c.c
/* Attach an orbiting prison orb around Dark Falz, placing its initial orbit position and enabling its part hitboxes. */
#define OV_SELF_02199B2C
#include "psz_ov019.h"

void BossDarkFalz_OrbitOrbAttach(char *orb, char *actor)
{
    BossDarkFalzVec3 orbit_pos, unit_fwd, world_sum, rotated_pos, anchor_pos, vel_delta;
    int speed_div, orbit_rad, height_quot, bob_cos, height_fx;
    unsigned short yaw_angle;

    speed_div = OV_S32_AT(actor, 0x188);
    bob_cos = (g_BossDarkFalz_SinCosTable[((OV_U16_AT(orb, 0x5a) >> 4) << 1) + 1] + DF_FX_ONE) >> 1;
    Fx32_DivPtr(&height_quot, &bob_cos, &speed_div);
    height_fx = height_quot;
    Fx32_MulToDst(&orbit_rad, &g_BossDarkFalz_OrbOrbitRadius, &speed_div);
    unit_fwd.x = 0;
    unit_fwd.y = 0;
    unit_fwd.z = DF_FX_ONE;
    CurveVec3_ScaleFx32(&orbit_pos, &unit_fwd, &orbit_rad);
    yaw_angle = OV_U16_AT(orb, 0x58);
    rotated_pos = orbit_pos;
    Math_RotateVecY(&rotated_pos, yaw_angle);
    BossDarkFalz_GetForwardOffsetPos(&anchor_pos, actor);
    G10_Vec3Add(&world_sum, &rotated_pos, &anchor_pos);
    orbit_pos = world_sum;
    orbit_pos.y = height_fx + DF_FX_ONE;
    G10_Vec3Sub(&vel_delta, &orbit_pos, OV_OFF_PTR(orb, 0xc));
    OV_PTR_AT(BossDarkFalzVec3, orb, 0x40) = vel_delta;
    OV_PTR_AT(BossDarkFalzVec3, orb, 0xc) = orbit_pos;
    G9EnemyPart_SetHitFlag(actor, OV_S32_AT(orb, 0x3c), 1);
    ColliderList_SetSlotActive(actor, OV_S32_AT(orb, 0x3c), 1);
    G9EnemyPart_SetGuardFlag(actor, OV_S32_AT(orb, 0x3c), 1);
    ColliderList_SetSlotParams(actor, OV_S32_AT(orb, 0x3c), OV_S32_AT(orb, 0xc), OV_S32_AT(orb, 0x14));
}
