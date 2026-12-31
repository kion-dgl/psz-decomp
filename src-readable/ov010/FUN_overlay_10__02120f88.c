// FUN_overlay_10__02120f88 - readable. matched: src/ov010/FUN_overlay_10__02120f88.c
/* Copy a 9-character wide nickname into the local profile and mark the roster dirty. */
#define OV_SELF_02120F88
#include "psz_ov010.h"

void WifiMenu_SaveLocalNickname(const void *srcName)
{
    if (srcName) {
        unsigned short nameCopy[10];
        nameCopy[0] = 0;
        nameCopy[9] = 0;
        WifiMenu_CopyWideName10(nameCopy, srcName);
        FriendMgr_CopySelfProfile(nameCopy);
        g_WifiMenu_Controller.rosterDirty = 1;
    }
}
