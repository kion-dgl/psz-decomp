// FUN_overlay_10__02120f68 - readable. matched: src/ov010/FUN_overlay_10__02120f68.c
/* Signal the WifiMenu controller to return to the top-level profile menu (target 0). */
#define OV_SELF_02120F68
#include "psz_ov010.h"

WifiMenuController *WifiMenu_RequestReturnMain(void)
{
    WifiMenuController *ctrl = &g_WifiMenu_Controller;

    ctrl->returnTarget = 0;
    ctrl->returnRequested = 1;
    return ctrl;
}
