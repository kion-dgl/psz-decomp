// FUN_overlay_19__02198ff8 - readable. matched: src/ov019/FUN_overlay_19__02198ff8.c
/* Release the visual effect handle owned by a Dark Falz burst-effect sub-object. */
#define OV_SELF_02198FF8
#include "psz_ov019.h"

void BossDarkFalz_BurstFxCleanup(unsigned int *burst_fx, void *actor)
{
    if (burst_fx[12] != ~0U) {
        FieldHandleTable_ReleaseEntry(actor, burst_fx[12]);
        burst_fx[12] = ~0U;
    }
}
