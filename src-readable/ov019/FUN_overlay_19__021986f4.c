// FUN_overlay_19__021986f4 - readable. matched: src/ov019/FUN_overlay_19__021986f4.c
/* Iterate over all 40 sub-object slots and remove every active sub-object by handle. */
#define OV_SELF_021986F4
#include "psz_ov019.h"

void BossDarkFalz_ReleaseAllSubObjs(unsigned int *actor_words)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        unsigned int *sub_obj = OV_PTR(unsigned int *, actor_words[54 + slot_idx]);
        if (sub_obj)
            BossDarkFalz_RemoveSubObjByHandle(actor_words, sub_obj[1]);
    }
}
