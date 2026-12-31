// FUN_overlay_19__0219a750 - readable. matched: src/ov019/FUN_overlay_19__0219a750.c
/* Release the visual effect handle owned by Dark Falz's ground shadow aura. */
#define OV_SELF_0219A750
#include "psz_ov019.h"

void BossDarkFalz_ShadowAuraCleanup(unsigned int *aura, void *actor)
{
    if (aura[12] != ~0U) {
        FieldHandleTable_ReleaseEntry(actor, aura[12]);
        aura[12] = ~0U;
    }
}
