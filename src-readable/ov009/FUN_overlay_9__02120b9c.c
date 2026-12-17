// FUN_overlay_9__02120b9c - readable. matched: src/ov009/FUN_overlay_9__02120b9c.c
/* Destroy an error dialog submenu's subobjects and free its heap allocation. */
#include "psz_ov009.h"

char *OptionMenu_ErrorDialogDeletingDtor(char *menu)
{
    SpriteMgr_AttachObject(menu + 112);
    SubBgMenu_DtorB(menu);
    psz_delete(menu);
    return menu;
}
