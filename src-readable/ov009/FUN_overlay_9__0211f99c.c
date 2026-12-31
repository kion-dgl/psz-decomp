// FUN_overlay_9__0211f99c - readable. matched: src/ov009/FUN_overlay_9__0211f99c.c
/* Destroy a confirmation dialog submenu's prompt sprite and base sub-BG menu state. */
#include "psz_ov009.h"

char *OptionMenu_ConfirmDialogDtor(char *menu)
{
    SpriteMgr_AttachObject(menu + 120);
    SubBgMenu_DtorB(menu);
    return menu;
}
