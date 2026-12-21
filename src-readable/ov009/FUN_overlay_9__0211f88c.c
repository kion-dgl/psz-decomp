// FUN_overlay_9__0211f88c - readable. matched: src/ov009/FUN_overlay_9__0211f88c.c
/* Destroy the mode-select menu, conditionally tear down the sub-HUD manager, and free memory. */
#include "psz_ov009.h"

void *OptionMenu_ModeSelectDeletingDtor(unsigned int *menu)
{
    menu[0] = OV_U32(g_OptionMenu_ModeSelectVtable);
    if (menu[4])
        SubHudMgr_Destroy();
    psz_delete(menu);
    return menu;
}
