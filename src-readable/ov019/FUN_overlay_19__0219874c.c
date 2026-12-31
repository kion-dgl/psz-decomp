// FUN_overlay_19__0219874c - readable. matched: src/ov019/FUN_overlay_19__0219874c.c
/* Return 1 if Dark Falz currently has at least one ready perimeter crystal sub-object. */
#define OV_SELF_0219874C
#include "psz_ov019.h"

int BossDarkFalz_HasActiveCrystal(void **actor_slots)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        int *sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
        if (sub_obj && sub_obj[2] == DF_SUBOBJ_CAT_CRYSTAL && DF_VCALL_PRED(sub_obj, 6))
            return 1;
    }
    return 0;
}
