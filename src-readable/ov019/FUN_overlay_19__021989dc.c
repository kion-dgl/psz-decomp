// FUN_overlay_19__021989dc - readable. matched: src/ov019/FUN_overlay_19__021989dc.c
/* Dispatch virtual fade-out action slot 5 to all active ground shadow-aura sub-objects (category 1). */
#define OV_SELF_021989DC
#include "psz_ov019.h"

void BossDarkFalz_FadeOutShadowAuras(void **actor_slots)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DF_SUBOBJ_MAX_SLOTS; slot_idx++) {
        int *sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
        if (sub_obj && sub_obj[2] == DF_SUBOBJ_CAT_SHADOW_AURA && DF_VCALL_PRED(sub_obj, 6)) {
            sub_obj = OV_PTR(int *, actor_slots[54 + slot_idx]);
            DF_VCALL_OWNER_INT(sub_obj, 5, actor_slots, 0);
        }
    }
}
