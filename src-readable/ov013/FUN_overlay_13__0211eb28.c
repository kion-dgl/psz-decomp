// FUN_overlay_13__0211eb28 - readable. matched: src/ov013/FUN_overlay_13__0211eb28.c
/* Allocate and construct a new lobby mode selection menu instance. */
#define OV_SELF_0211eb28
#include "psz_ov013.h"

MpModeSelectMenu *MpModeSelectMenu_Create(int initial_mode)
{
    MpModeSelectMenu *menu = psz_new(sizeof(MpModeSelectMenu));

    if (menu)
        menu = MpModeSelectMenu_Ctor(menu, initial_mode);
    return menu;
}
