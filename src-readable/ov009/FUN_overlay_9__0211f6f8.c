// FUN_overlay_9__0211f6f8 - readable. matched: src/ov009/FUN_overlay_9__0211f6f8.c
/* Destroy a status prompt submenu's prompt sprite and base sub-BG menu state without freeing memory. */
#include "psz_ov009.h"

char *OptionMenu_StatusPromptDtor(char *menu)
{
    SpriteMgr_AttachObject(menu + 116);
    SubBgMenu_DtorB(menu);
    return menu;
}
