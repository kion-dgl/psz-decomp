// FUN_overlay_9__0211fe78 - readable. matched: src/ov009/FUN_overlay_9__0211fe78.c
/* Shut down PictoChat/touch-menu systems and release the lobby-wait text canvas and prompt sprite. */
#include "psz_ov009.h"

void *OptionMenu_LobbyWaitDtor(char *menu)
{
    OV_S32_AT(menu, 0) = OV_U32(g_OptionMenu_LobbyWaitVtable);
    TextBoxCanvas_ClearSurface(menu + 16, 0);
    PaletteFade_Reset(menu + 16);
    TouchMenuMgr_Shutdown();
    MenuMgr_ReleaseInactiveOwner();
    SpriteMgr_AttachObject(menu + 84);
    PaletteFade_NullCallback(menu + 16);
    return menu;
}
