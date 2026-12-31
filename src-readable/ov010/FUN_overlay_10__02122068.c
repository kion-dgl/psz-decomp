// FUN_overlay_10__02122068 - readable. matched: src/ov010/FUN_overlay_10__02122068.c
/* Allocate and construct a ProfileMenu, returning its cursor interface subobject (+144). */
#define OV_SELF_02122068
#include "psz_ov010.h"

void *WifiMenu_CreateProfileMenu(int initialSel)
{
    char *menu = OV_CPTR(psz_new(164));

    if (menu)
        menu = OV_CPTR(WifiMenu_ProfileMenu_Ctor(menu, initialSel));
    if (menu)
        menu += 144;
    return menu;
}
