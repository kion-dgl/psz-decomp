// FUN_overlay_19__02198f70 - readable. matched: src/ov019/FUN_overlay_19__02198f70.c
/* Construct a one-shot Dark Falz cast-burst effect sub-object at the supplied world position. */
#define OV_SELF_02198F70
#include "psz_ov019.h"

void *BossDarkFalz_BurstFxCtor(unsigned int *burst_fx, const BossDarkFalzVec3 *spawn_pos)
{
    BossDarkFalz_SubObjBaseCtor(burst_fx);
    burst_fx[0] = OV_U32(g_BossDarkFalz_BurstFxVtable);
    burst_fx[12] = ~0u;
    OV_PTR_AT(BossDarkFalzVec3, burst_fx, 12) = *spawn_pos;
    return burst_fx;
}
