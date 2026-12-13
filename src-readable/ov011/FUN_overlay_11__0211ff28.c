// FUN_overlay_11__0211ff28 - readable. matched: src/ov011/FUN_overlay_11__0211ff28.c
/* Return the animation player pointer stored in the given slot, or null if out of range. */
#define OV_SELF_0211FF28
#include "psz_ov011.h"

void *CharCreate_AnimGetSlot(unsigned int slot_idx)
{
    if (slot_idx >= CHARCREATE_ANIM_SLOT_COUNT)
        return 0;
    return g_CharCreate_AnimSlots[slot_idx];
}
