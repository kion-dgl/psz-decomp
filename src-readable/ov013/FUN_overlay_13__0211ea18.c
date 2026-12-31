// FUN_overlay_13__0211ea18 - readable. matched: src/ov013/FUN_overlay_13__0211ea18.c
/* Free the lobby mode selection menu allocation and return its pointer. */
#define OV_SELF_0211ea18
#include "psz_ov013.h"

MpModeSelectMenu *MpModeSelectMenu_DeletingDtor(MpModeSelectMenu *menu)
{
    psz_delete(menu);
    return menu;
}
