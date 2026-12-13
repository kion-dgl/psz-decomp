// FUN_overlay_10__02122050 - readable. matched: src/ov010/FUN_overlay_10__02122050.c
/* Allocate and construct the friend-roster scroll list menu with initialSel highlighted. */
#define OV_SELF_02122050
#include "psz_ov010.h"

void *WifiMenu_CreateFriendListMenu(unsigned int initialSel)
{
    void *listMenu = psz_new(124);

    if (listMenu)
        return WifiMenu_FriendList_Ctor(listMenu, initialSel);
    return listMenu;
}
