// FUN_overlay_18__0211f920 - readable. matched: src/ov018/FUN_overlay_18__0211f920.c
/* Return the 2D animation player pointer for a pool slot, or null if out of range. */
#define OV_SELF_0211F920
#include "psz_ov018.h"

void *WirelessMenu_AnimGet(unsigned int slot_idx)
{
    if (slot_idx >= WIRELESSMENU_ANIM_POOL_COUNT)
        return 0;
    return g_WirelessMenu_AnimPool.slots[slot_idx];
}
