// FUN_overlay_10__021210d8 - readable. matched: src/ov010/FUN_overlay_10__021210d8.c
/* Reset all WifiMenu controller state fields, rebuild local friend data, and release any active menu. */
#define OV_SELF_021210D8
#include "psz_ov010.h"

void WifiMenu_Controller_Reset(int *ctrl)
{
    ctrl[0] = 0;
    ctrl[1] = 0;
    ctrl[2] = -1;
    ctrl[3] = 0;
    ctrl[4] = 0;
    ctrl[5] = 0;
    ctrl[6] = -1;
    OV_S8_AT(ctrl, 28) = 0;
    ctrl[11] = 0;
    ctrl[12] = 0;
    ctrl[13] = 0;
    ctrl[14] = 0;
    ctrl[15] = 0;
    ctrl[16] = 0;
    ctrl[17] = 0;
    FriendMgr_BuildLocalFriendData(ctrl + 7);
    WifiMenu_Controller_ReleaseMenu(ctrl + 18);
}
