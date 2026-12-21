// FUN_overlay_9__0211f5d4 - readable. matched: src/ov009/FUN_overlay_9__0211f5d4.c
/* Allocate and construct a 2-option join-mode selector submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateJoinModeMenu(int initial_sel)
{
    void *menu = psz_new(20);

    if (menu)
        menu = OptionMenu_JoinModeCtor(menu, initial_sel);
    return menu;
}
