// FUN_overlay_10__021217e0 - readable. matched: src/ov010/FUN_overlay_10__021217e0.c
/* Construct the scrollable friend-roster list widget and invalidate its cached selection index. */
#define OV_SELF_021217E0
#include "psz_ov010.h"

void *WifiMenu_FriendList_Ctor(unsigned int *listMenu, unsigned int initialSel)
{
    ScrollListUi_Ctor(listMenu, 0, initialSel);
    listMenu[0] = OV_U32(g_WifiMenu_FriendListVtable);
    listMenu[30] = ~0U;
    return listMenu;
}
