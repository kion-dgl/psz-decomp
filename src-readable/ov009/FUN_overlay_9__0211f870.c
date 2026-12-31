// FUN_overlay_9__0211f870 - readable. matched: src/ov009/FUN_overlay_9__0211f870.c
/* Restore the mode-select vtable and destroy the sub-HUD manager if this menu owns it. */
#include "psz_ov009.h"

void *OptionMenu_ModeSelectDtor(unsigned int *menu)
{
    menu[0] = OV_U32(g_OptionMenu_ModeSelectVtable);
    if (menu[4])
        SubHudMgr_Destroy();
    return menu;
}
