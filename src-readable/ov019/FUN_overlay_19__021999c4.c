// FUN_overlay_19__021999c4 - readable. matched: src/ov019/FUN_overlay_19__021999c4.c
/* Construct an orbiting Dark Falz prison orb (category 3) with initial orbit angles, HP=6, and collider part index. */
#define OV_SELF_021999C4
#define OV019_CONST_INVALID_COL
#include "psz_ov019.h"

void *BossDarkFalz_OrbitOrbCtor(int *orb, BossDarkFalzVec3 *spawn_pos, unsigned short orbit_angle, int orb_slot)
{
    BossDarkFalzVec3 init_scale;

    BossDarkFalz_SubObjBaseCtor(orb);
    OV_VPTR_AT(orb, 0) = g_BossDarkFalz_OrbitOrbVtable;
    orb[12] = -1;
    orb[13] = -1;
    orb[14] = g_BossDarkFalz_InvalidCollider;
    orb[15] = -1;
    vec3_set(orb + 16, 0, 0, 0);
    vec3_set(orb + 19, 0, 0, 0);
    OV_U16_AT(orb, 0x58) = 0;
    OV_U16_AT(orb, 0x5a) = 0;
    orb[23] = 0;
    orb[24] = 0;
    orb[25] = 0;
    orb[26] = 0;
    orb[27] = 0;
    orb[28] = 0;
    OV_PTR_AT(BossDarkFalzVec3, orb, 12) = *spawn_pos;
    orb[4] = 0;
    OV_U16_AT(orb, 0x58) = orbit_angle;
    OV_U16_AT(orb, 0x5a) = orbit_angle;
    orb[10] = orb_slot;
    orb[9] = 1;
    orb[15] = orb_slot + 3;
    orb[24] = 6;
    orb[25] = 0;
    orb[2] = DF_SUBOBJ_CAT_ORBIT_ORB;
    orb[28] = (orb_slot * 2) % 15;
    init_scale.x = DF_FX_ONE;
    init_scale.y = 0;
    init_scale.z = DF_FX_ONE;
    OV_PTR_AT(BossDarkFalzVec3, orb, 76) = init_scale;
    return orb;
}
