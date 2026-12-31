// FUN_overlay_10__02120348 - readable. matched: src/ov010/FUN_overlay_10__02120348.c
/* Construct the friend-action menu for friendIdx, refreshing the sub-screen info card and options. */
#define OV_SELF_02120348
#include "psz_ov010.h"

void *WifiMenu_FriendAction_Ctor(char *menu, int friendIdx)
{
    void *infoCard;
    signed char *friendRecord;

    WifiMenu_Panel_Ctor(menu, 2);
    ShopRangeCursor_Ctor(menu + 144, 2, 1);
    OV_U32_AT(menu, 0) = OV_U32(g_WifiMenu_FriendActionVtable);
    OV_U32_AT(menu, 144) = OV_U32(g_WifiMenu_FriendActionCursorVtable);
    OV_S32_AT(menu, 160) = friendIdx;
    OV_U32_AT(menu, 164) = 0;
    OV_U32_AT(menu, 168) = 2;
    OV_U32_AT(menu, 172) = 0;
    infoCard = WifiMenu_InfoCard_GetInstance();
    if (infoCard)
        WifiMenu_InfoCard_ShowFriend(infoCard, OV_S32_AT(menu, 160));
    friendRecord = OV_PTR(signed char *, WifiRoster_GetActiveRecordByOrdinal(friendIdx));
    if (friendRecord && friendRecord[0])
        OV_U32_AT(menu, 168) = 1;
    WifiMenu_FriendAction_ShowOptions(menu);
    return menu;
}
