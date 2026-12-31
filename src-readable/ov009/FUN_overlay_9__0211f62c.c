// FUN_overlay_9__0211f62c - readable. matched: src/ov009/FUN_overlay_9__0211f62c.c
/* Allocate and construct a confirmation dialog submenu initialized to the given dialog index. */
#include "psz_ov009.h"

void *OptionMenu_CreateConfirmDialog(int dialog_idx)
{
    void *menu = psz_new(128);

    if (menu)
        menu = OptionMenu_ConfirmDialogCtor(menu, dialog_idx);
    return menu;
}
