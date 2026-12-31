// FUN_overlay_9__0211f58c - readable. matched: src/ov009/FUN_overlay_9__0211f58c.c
/* Allocate and construct a lobby-wait submenu in the given role and mark its phase active. */
#include "psz_ov009.h"

void *OptionMenu_CreateLobbyWaitActive(unsigned int role_mode)
{
    unsigned int *menu = psz_new(92);

    if (menu)
        menu = OptionMenu_LobbyWaitCtor(menu, role_mode);
    if (menu)
        menu[2] = 1;
    return menu;
}
