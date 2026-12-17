// FUN_overlay_19__0219a778 - readable. matched: src/ov019/FUN_overlay_19__0219a778.c
/* Construct a Dark Falz aerial-swoop ground trail effect sub-object snapped to Y=0. */
#define OV_SELF_0219A778
#include "psz_ov019.h"

void *BossDarkFalz_TrailFxCtor(unsigned int *trail_fx, const BossDarkFalzVec3 *spawn_pos)
{
    BossDarkFalz_SubObjBaseCtor(trail_fx);
    trail_fx[0] = OV_U32(g_BossDarkFalz_TrailFxVtable);
    trail_fx[12] = ~0u;
    OV_PTR_AT(BossDarkFalzVec3, trail_fx, 12) = *spawn_pos;
    trail_fx[4] = 0;
    return trail_fx;
}
