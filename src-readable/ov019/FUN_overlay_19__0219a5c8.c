// FUN_overlay_19__0219a5c8 - readable. matched: src/ov019/FUN_overlay_19__0219a5c8.c
/* Construct Dark Falz's ground shadow-aura sub-object (category 1) with initial position and yaw. */
#define OV_SELF_0219A5C8
#include "psz_ov019.h"

int *BossDarkFalz_ShadowAuraCtor(int *aura, const BossDarkFalzVec3 *spawn_pos, int yaw_angle)
{
    BossDarkFalz_SubObjBaseCtor(aura);
    aura[0] = OV_U32(g_BossDarkFalz_ShadowAuraVtable);
    aura[12] = -1;
    aura[13] = 0;
    aura[2] = DF_SUBOBJ_CAT_SHADOW_AURA;
    OV_PTR_AT(BossDarkFalzVec3, aura, 12) = *spawn_pos;
    OV_S16_AT(aura, 24) = yaw_angle;
    aura[9] = 0;
    return aura;
}
