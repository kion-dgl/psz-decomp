// FUN_overlay_9__0211f618 - readable. matched: src/ov009/FUN_overlay_9__0211f618.c
/* Allocate and construct a mode-0 status prompt submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateStatusPromptMode0(void)
{
    void *menu = psz_new(124);

    if (menu)
        menu = OptionMenu_StatusPromptCtor(menu, 0);
    return menu;
}
