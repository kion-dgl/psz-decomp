// FUN_overlay_10__02120468 - readable. matched: src/ov010/FUN_overlay_10__02120468.c
/* Switch the friend-action menu to the Yes/No friend-deletion confirmation prompt. */
#define OV_SELF_02120468
#include "psz_ov010.h"

void WifiMenu_FriendAction_ShowDelete(char *menu)
{
    void *mainMsgs, *commonMsgs;

    OV_U32_AT(menu, 164) = 1;
    OV_U32_AT(menu, 172) = OV_U32_AT(menu, 164);
    OV_U32_AT(menu, 152) = 2;
    OV_U32_AT(menu, 148) = 1;
    OV_U32_AT(menu, 156) = 0;
    mainMsgs = MsgTableMgr_GetSlot(0);
    commonMsgs = MsgTableMgr_GetSlot(1);
    if (!mainMsgs || !commonMsgs)
        return;
    WifiMenu_Panel_DrawTitleText(menu, 0, 0, 0);
    WifiMenu_Panel_DrawTitleText(menu, MsgTable_LookupPair(mainMsgs, 5, 6), 0, 0);
    WifiMenu_Panel_DrawBodyText(menu, 0, 0, 0);
    WifiMenu_Panel_DrawBodyText(menu, MsgTable_LookupPair(mainMsgs, 6, 2), 100, 0);
    WifiMenu_Panel_DrawBodyText(menu, MsgTable_LookupPair(commonMsgs, 2, 0), 100, 41);
    WifiMenu_Panel_DrawBodyText(menu, MsgTable_LookupPair(commonMsgs, 2, 1), 100, 51);
}
