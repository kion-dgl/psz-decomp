// FUN_overlay_9__0211f70c - readable. matched: src/ov009/FUN_overlay_9__0211f70c.c
/* Destroy a status prompt submenu's subobjects and free its heap allocation. */
#include "psz_ov009.h"

char *OptionMenu_StatusPromptDeletingDtor(char *menu)
{
    SpriteMgr_AttachObject(menu + 116);
    SubBgMenu_DtorB(menu);
    psz_delete(menu);
    return menu;
}
