// FUN_overlay_9__02120b88 - readable. matched: src/ov009/FUN_overlay_9__02120b88.c
/* Destroy an error dialog submenu's prompt sprite and base sub-BG menu state without freeing memory. */
#include "psz_ov009.h"

char *OptionMenu_ErrorDialogDtor(char *menu)
{
    SpriteMgr_AttachObject(menu + 112);
    SubBgMenu_DtorB(menu);
    return menu;
}
