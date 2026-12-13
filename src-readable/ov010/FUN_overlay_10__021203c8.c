// FUN_overlay_10__021203c8 - readable. matched: src/ov010/FUN_overlay_10__021203c8.c
/* Non-deleting destructor for the friend-action menu. */
#define OV_SELF_021203C8
#include "psz_ov010.h"

char *WifiMenu_FriendAction_Dtor(char *menu)
{
    WifiMenu_Panel_Dtor(menu);
    return menu;
}
