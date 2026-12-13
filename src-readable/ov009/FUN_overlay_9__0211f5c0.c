// FUN_overlay_9__0211f5c0 - readable. matched: src/ov009/FUN_overlay_9__0211f5c0.c
/* Allocate and construct a host-role lobby-wait submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateLobbyWaitHost(void)
{
    void *menu = psz_new(92);

    if (menu)
        menu = OptionMenu_LobbyWaitCtor(menu, 0);
    return menu;
}
