// FUN_overlay_10__02121010 - readable. matched: src/ov010/FUN_overlay_10__02121010.c
/* Update an existing friend's wide nickname by active ordinal and mark the roster dirty. */
#define OV_SELF_02121010
#include "psz_ov010.h"

void WifiMenu_SaveFriendNickname(const void *srcName, int activeOrdinal)
{
    unsigned short nameCopy[10];
    char *friendRecord;

    if (srcName) {
        friendRecord = WifiRoster_GetActiveRecordByOrdinal(activeOrdinal);
        if (friendRecord) {
            nameCopy[0] = 0;
            nameCopy[9] = 0;
            WifiMenu_CopyWideName10(nameCopy, srcName);
            SelfProfile_CopyOut(friendRecord + 16, nameCopy);
            g_WifiMenu_Controller.rosterDirty = 1;
        }
    }
}
