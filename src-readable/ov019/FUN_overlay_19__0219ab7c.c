// FUN_overlay_19__0219ab7c - readable. matched: src/ov019/FUN_overlay_19__0219ab7c.c
/* Release the visual effect handle owned by a Dark Falz perimeter crystal. */
#define OV_SELF_0219AB7C
#include "psz_ov019.h"

void BossDarkFalz_CrystalCleanup(unsigned int *crystal, void *actor)
{
    if (crystal[12] != ~0U) {
        FieldHandleTable_ReleaseEntry(actor, crystal[12]);
        crystal[12] = ~0U;
    }
}
