// FUN_overlay_9__0211f604 - readable. matched: src/ov009/FUN_overlay_9__0211f604.c
/* Allocate and construct a mode-1 status prompt submenu. */
#include "psz_ov009.h"

void *OptionMenu_CreateStatusPromptMode1(void)
{
    void *menu = psz_new(124);

    if (menu)
        menu = OptionMenu_StatusPromptCtor(menu, 1);
    return menu;
}
