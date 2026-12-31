// FUN_overlay_9__0211feb4 - readable. matched: src/ov009/FUN_overlay_9__0211feb4.c
/* Destroy the lobby-wait submenu's UI resources and free its heap allocation. */
#include "psz_ov009.h"

void *OptionMenu_LobbyWaitDeletingDtor(char *menu)
{
    OV_U32_AT(menu, 0) = OV_U32(g_OptionMenu_LobbyWaitVtable);
    TextBoxCanvas_ClearSurface(menu + 16, 0);
    PaletteFade_Reset(menu + 16);
    TouchMenuMgr_Shutdown();
    MenuMgr_ReleaseInactiveOwner();
    SpriteMgr_AttachObject(menu + 84);
    PaletteFade_NullCallback(menu + 16);
    psz_delete(menu);
    return menu;
}
