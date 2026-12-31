// FUN_overlay_10__021217a4 - readable. matched: src/ov010/FUN_overlay_10__021217a4.c
/* Construct the global WifiMenu controller, initializing its active-menu slot and resetting state. */
#define OV_SELF_021217A4
#include "psz_ov010.h"

void *WifiMenu_Controller_Ctor(int *ctrl)
{
    const int *defaults = g_WifiMenu_ControllerDefaults;

    ctrl[18] = 0;
    ctrl[19] = 0;
    ctrl[20] = defaults[30];
    ctrl[21] = defaults[31];
    ctrl[22] = 0;
    WifiMenu_Controller_ReleaseMenu(ctrl + 18);
    WifiMenu_Controller_Reset(ctrl);
    return ctrl;
}
