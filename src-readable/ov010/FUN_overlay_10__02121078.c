// FUN_overlay_10__02121078 - readable. matched: src/ov010/FUN_overlay_10__02121078.c
/* Record the currently highlighted friend index in the global WifiMenu controller. */
#define OV_SELF_02121078
#include "psz_ov010.h"

void WifiMenu_SetSelectedFriendIndex(int friendIdx)
{
    g_WifiMenu_Controller.selectedFriendIndex = friendIdx;
}
