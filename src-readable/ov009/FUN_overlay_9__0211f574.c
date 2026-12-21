// FUN_overlay_9__0211f574 - readable. matched: src/ov009/FUN_overlay_9__0211f574.c
/* Allocate and construct a difficulty/area filter selection submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateFilterMenu(int init_option)
{
    void *menu = psz_new(124);

    if (menu)
        menu = OptionMenu_FilterMenuCtor(menu, init_option);
    return menu;
}
