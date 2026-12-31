// FUN_overlay_10__02120fd4 - readable. matched: src/ov010/FUN_overlay_10__02120fd4.c
/* Write a newly registered friend's wide nickname by raw slot index and mark the roster dirty. */
#define OV_SELF_02120FD4
#include "psz_ov010.h"

void WifiMenu_SaveNewFriendName(const void *srcName, int rawSlotIdx)
{
    unsigned short nameCopy[10];
    char *friendRecord;

    if (srcName) {
        friendRecord = WifiRoster_GetRecordByIndex(rawSlotIdx);
        if (friendRecord) {
            nameCopy[0] = 0;
            nameCopy[9] = 0;
            WifiMenu_CopyWideName10(nameCopy, srcName);
            SelfProfile_CopyOut(friendRecord + 16, nameCopy);
            g_WifiMenu_Controller.rosterDirty = 1;
        }
    }
}
