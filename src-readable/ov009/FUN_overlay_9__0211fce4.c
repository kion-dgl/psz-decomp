// FUN_overlay_9__0211fce4 - readable. matched: src/ov009/FUN_overlay_9__0211fce4.c
/* Restore the join-mode vtable and destroy the sub-HUD manager if this menu owns it. */
#include "psz_ov009.h"

void *OptionMenu_JoinModeDtor(unsigned int *menu)
{
    menu[0] = OV_U32(g_OptionMenu_JoinModeVtable);
    if (menu[4])
        SubHudMgr_Destroy();
    return menu;
}
