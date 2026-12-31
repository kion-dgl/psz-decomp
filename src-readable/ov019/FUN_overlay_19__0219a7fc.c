// FUN_overlay_19__0219a7fc - readable. matched: src/ov019/FUN_overlay_19__0219a7fc.c
/* Release the visual effect handle owned by a Dark Falz swoop trail sub-object. */
#define OV_SELF_0219A7FC
#include "psz_ov019.h"

void BossDarkFalz_TrailFxCleanup(unsigned int *trail_fx, void *actor)
{
    if (trail_fx[12] != ~0U) {
        FieldHandleTable_ReleaseEntry(actor, trail_fx[12]);
        trail_fx[12] = ~0U;
    }
}
