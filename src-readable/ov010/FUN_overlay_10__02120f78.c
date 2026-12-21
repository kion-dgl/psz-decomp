// FUN_overlay_10__02120f78 - readable. matched: src/ov010/FUN_overlay_10__02120f78.c
/* Signal the WifiMenu controller to return to the friend-action/list menu (target 2). */
#define OV_SELF_02120F78
#include "psz_ov010.h"

WifiMenuController *WifiMenu_RequestReturnFriendList(void)
{
    WifiMenuController *ctrl = &g_WifiMenu_Controller;

    ctrl->returnTarget = 2;
    ctrl->returnRequested = 1;
    return ctrl;
}
