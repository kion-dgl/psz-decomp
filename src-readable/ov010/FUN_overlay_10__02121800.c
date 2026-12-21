// FUN_overlay_10__02121800 - readable. matched: src/ov010/FUN_overlay_10__02121800.c
/* Non-deleting destructor for the friend-roster list widget. */
#define OV_SELF_02121800
#include "psz_ov010.h"

char *WifiMenu_FriendList_Dtor(char *listMenu)
{
    UiDialogPanel_DtorB(listMenu);
    return listMenu;
}
