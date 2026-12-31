// FUN_overlay_9__0211f55c - readable. matched: src/ov009/FUN_overlay_9__0211f55c.c
/* Allocate and construct an error dialog submenu with the given error option code. */
#include "psz_ov009.h"

void *OptionMenu_CreateErrorDialog(int error_option)
{
    void *menu = psz_new(120);

    if (menu)
        menu = OptionMenu_ErrorDialogCtor(menu, error_option);
    return menu;
}
