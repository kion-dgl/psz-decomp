// FUN_overlay_19__02198500 - readable. matched: src/ov019/FUN_overlay_19__02198500.c
/* Find an active perimeter crystal sub-object (category 2) matching the given crystal slot index. */
#define OV_SELF_02198500
#include "psz_ov019.h"

void *BossDarkFalz_FindCrystalBySlot(void **actor_slots, int crystal_slot)
{
    int slot_idx;

    if (crystal_slot < 0 || crystal_slot >= DF_SUBOBJ_MAX_SLOTS)
        return 0;
    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        int *sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
        if (sub_obj && sub_obj[2] == DF_SUBOBJ_CAT_CRYSTAL && DF_VCALL_PRED(sub_obj, 6)) {
            sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
            if (crystal_slot == sub_obj[10])
                return sub_obj;
        }
    }
    return 0;
}
