// FUN_overlay_18__0211f8fc - readable. matched: src/ov018/FUN_overlay_18__0211f8fc.c
/* Destroy the 2D animation player occupying the given pool slot and clear its pointer. */
#define OV_SELF_0211F8FC
#include "psz_ov018.h"

void WirelessMenu_AnimDestroy(unsigned int slot_idx)
{
    if (slot_idx < WIRELESSMENU_ANIM_POOL_COUNT) {
        void *player = g_WirelessMenu_AnimPool.slots[slot_idx];
        if (player) {
            if (player)
                OV018_VCALL_SLOT(player, 1);
            g_WirelessMenu_AnimPool.slots[slot_idx] = 0;
        }
    }
}
