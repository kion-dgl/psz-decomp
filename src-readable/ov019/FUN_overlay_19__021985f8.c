// FUN_overlay_19__021985f8 - readable. matched: src/ov019/FUN_overlay_19__021985f8.c
/* Find an active orbiting prison orb (category 3) matching the given orb slot index. */
#define OV_SELF_021985F8
#include "psz_ov019.h"

void *BossDarkFalz_FindOrbitOrbBySlot(void **actor_slots, int orb_slot)
{
    int slot_idx;

    if (orb_slot < 0 || orb_slot >= DF_SUBOBJ_MAX_SLOTS)
        return 0;
    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        int *sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
        if (sub_obj && sub_obj[2] == DF_SUBOBJ_CAT_ORBIT_ORB && DF_VCALL_PRED(sub_obj, 6)) {
            sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
            if (orb_slot == sub_obj[10])
                return sub_obj;
        }
    }
    return 0;
}
