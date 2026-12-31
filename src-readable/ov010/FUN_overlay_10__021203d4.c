// FUN_overlay_10__021203d4 - readable. matched: src/ov010/FUN_overlay_10__021203d4.c
/* Deleting destructor for the friend-action menu. */
#define OV_SELF_021203D4
#include "psz_ov010.h"

char *WifiMenu_FriendAction_DeletingDtor(char *menu)
{
    WifiMenu_Panel_Dtor(menu);
    psz_delete(menu);
    return menu;
}
