// FUN_overlay_19__02198418 - readable. matched: src/ov019/FUN_overlay_19__02198418.c
/* Return 1 if any of Dark Falz's 40 sub-object slots is free, or 0 if full. */
#define OV_SELF_02198418
#include "psz_ov019.h"

int BossDarkFalz_HasFreeSubObjSlot(unsigned int *actor_words)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++)
        if (!actor_words[54 + slot_idx])
            return 1;
    return 0;
}
