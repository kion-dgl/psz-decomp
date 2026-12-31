// FUN_overlay_9__0211fd00 - readable. matched: src/ov009/FUN_overlay_9__0211fd00.c
/* Destroy the join-mode menu, conditionally tear down the sub-HUD manager, and free memory. */
#include "psz_ov009.h"

void *OptionMenu_JoinModeDeletingDtor(unsigned int *menu)
{
    menu[0] = OV_U32(g_OptionMenu_JoinModeVtable);
    if (menu[4])
        SubHudMgr_Destroy();
    psz_delete(menu);
    return menu;
}
