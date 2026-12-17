// FUN_overlay_19__02198a5c - readable. matched: src/ov019/FUN_overlay_19__02198a5c.c
/* Return the hit-scale fixed-point multiplier for a Dark Falz body part or orbit orb (slots 3-6). */
#define OV_SELF_02198A5C
#include "psz_ov019.h"

void BossDarkFalz_GetPartHitScale(void *actor, int part_id, unsigned int *out_scale)
{
    *out_scale = DF_FX_ONE;
    if (part_id >= 3 && part_id <= 6) {
        unsigned int *orb = OV_PTR(unsigned int *, BossDarkFalz_FindOrbitOrbBySlot(actor, part_id - 3));
        if (orb)
            *out_scale = orb[4];
    }
}
