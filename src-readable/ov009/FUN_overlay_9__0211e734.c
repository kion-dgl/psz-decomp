// FUN_overlay_9__0211e734 - readable. matched: src/ov009/FUN_overlay_9__0211e734.c
/* Tear down the global HUD singleton, destroy the active submenu child, and reset its slot header. */
#define OV_SELF_0211E734
#include "psz_ov009.h"

void OptionMenu_ReleaseActiveMenu(OptionMenuSlotHolder *holder)
{
    HudMgr_DestroySingleton();
    if (holder->active_menu) {
        if (holder->active_menu)
            (*holder->active_menu)->destroy(holder->active_menu);
        holder->active_menu = 0;
    }
    G8PairSlot_Copy8(&holder->pair_lo, &g_OptionMenu_EmptySlotHeader);
    holder->busy_flag = 0;
}
