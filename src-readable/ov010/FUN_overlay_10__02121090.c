// FUN_overlay_10__02121090 - readable. matched: src/ov010/FUN_overlay_10__02121090.c
/* Flag a friend-list sort-order toggle request on the global WifiMenu controller. */
#define OV_SELF_02121090
#include "psz_ov010.h"

void WifiMenu_RequestSortToggle(void)
{
    g_WifiMenu_Controller.sortToggleRequested = 1;
}
