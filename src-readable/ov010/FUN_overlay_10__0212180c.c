// FUN_overlay_10__0212180c - readable. matched: src/ov010/FUN_overlay_10__0212180c.c
/* Deleting destructor for the friend-roster list widget. */
#define OV_SELF_0212180C
#include "psz_ov010.h"

char *WifiMenu_FriendList_DeletingDtor(char *listMenu)
{
    UiDialogPanel_DtorB(listMenu);
    psz_delete(listMenu);
    return listMenu;
}
