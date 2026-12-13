// FUN_overlay_10__02122034 - readable. matched: src/ov010/FUN_overlay_10__02122034.c
/* Allocate and construct a FriendActionMenu, returning its cursor interface subobject (+144). */
#define OV_SELF_02122034
#include "psz_ov010.h"

void *WifiMenu_CreateFriendActionMenu(int friendIdx)
{
    char *menu = OV_CPTR(psz_new(176));

    if (menu)
        menu = OV_CPTR(WifiMenu_FriendAction_Ctor(menu, friendIdx));
    if (menu)
        menu += 144;
    return menu;
}
