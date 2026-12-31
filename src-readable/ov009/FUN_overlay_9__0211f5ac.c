// FUN_overlay_9__0211f5ac - readable. matched: src/ov009/FUN_overlay_9__0211f5ac.c
/* Allocate and construct a guest-role lobby-wait submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateLobbyWaitGuest(void)
{
    void *menu = psz_new(92);

    if (menu)
        menu = OptionMenu_LobbyWaitCtor(menu, 1);
    return menu;
}
