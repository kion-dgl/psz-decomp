// FUN_overlay_13__0211eb40 - readable. matched: src/ov013/FUN_overlay_13__0211eb40.c
/* Dispatch a lobby submenu factory entry by index and return the constructed menu. */
#define OV_SELF_0211eb40
#include "psz_ov013.h"

void *MpLobby_CreateSubMenu(unsigned int menu_index, int context)
{
    MpSubMenuFactoryFn factory = g_MpLobby_SubMenuFactories[menu_index];

    if (factory)
        return factory(context);
    return 0;
}
