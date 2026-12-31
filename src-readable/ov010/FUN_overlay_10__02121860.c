// FUN_overlay_10__02121860 - readable. matched: src/ov010/FUN_overlay_10__02121860.c
/* Update the friend-roster scroll list, handle X-button sort toggle, and sync the sub-screen card. */
#define OV_SELF_02121860
#include "psz_ov010.h"

int WifiMenu_FriendList_Update(char *listMenu, unsigned int inputMask)
{
    int updateStatus, curIndex;
    void *infoCard;

    if (Pad_IsRepeatPressed(1024))
        WifiMenu_RequestSortToggle();
    updateStatus = ScrollListUi_Update(listMenu, inputMask);
    curIndex = OV_S32_AT(listMenu, 4);
    if (OV_S32_AT(listMenu, 120) != curIndex) {
        OV_S32_AT(listMenu, 120) = curIndex;
        infoCard = WifiMenu_InfoCard_GetInstance();
        if (infoCard)
            WifiMenu_InfoCard_ShowFriend(infoCard, curIndex);
    }
    WifiMenu_SetSelectedFriendIndex(curIndex);
    return updateStatus;
}
