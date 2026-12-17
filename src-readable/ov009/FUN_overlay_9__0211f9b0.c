// FUN_overlay_9__0211f9b0 - readable. matched: src/ov009/FUN_overlay_9__0211f9b0.c
/* Destroy a confirmation dialog submenu's subobjects and free its heap allocation. */
#include "psz_ov009.h"

char *OptionMenu_ConfirmDialogDeletingDtor(char *menu)
{
    SpriteMgr_AttachObject(menu + 120);
    SubBgMenu_DtorB(menu);
    psz_delete(menu);
    return menu;
}
