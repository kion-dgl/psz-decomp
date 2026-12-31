// FUN_overlay_19__02198a1c - readable. matched: src/ov019/FUN_overlay_19__02198a1c.c
/* Return 1 if Dark Falz currently has at least one active shadow-aura sub-object. */
#define OV_SELF_02198A1C
#include "psz_ov019.h"

int BossDarkFalz_HasActiveShadowAura(void **actor_slots)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        int *sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
        if (sub_obj && sub_obj[2] == DF_SUBOBJ_CAT_SHADOW_AURA && DF_VCALL_PRED(sub_obj, 6))
            return 1;
    }
    return 0;
}
