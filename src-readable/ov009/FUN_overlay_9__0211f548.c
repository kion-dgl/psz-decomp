// FUN_overlay_9__0211f548 - readable. matched: src/ov009/FUN_overlay_9__0211f548.c
/* Allocate and construct a mode-2 status prompt submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateStatusPromptMode2(void)
{
    void *menu = psz_new(124);

    if (menu)
        menu = OptionMenu_StatusPromptCtor(menu, 2);
    return menu;
}
