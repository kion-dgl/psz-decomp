// FUN_overlay_9__0211f5ec - readable. matched: src/ov009/FUN_overlay_9__0211f5ec.c
/* Allocate and construct a 3-option wireless mode-select submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateModeSelectMenu(int initial_sel)
{
    void *menu = psz_new(20);

    if (menu)
        menu = OptionMenu_ModeSelectCtor(menu, initial_sel);
    return menu;
}
