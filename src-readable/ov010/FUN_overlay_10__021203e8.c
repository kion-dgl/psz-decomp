// FUN_overlay_10__021203e8 - readable. matched: src/ov010/FUN_overlay_10__021203e8.c
/* Switch the friend-action menu to its top-level option list (rename / delete) and draw labels. */
#define OV_SELF_021203E8
#include "psz_ov010.h"

void WifiMenu_FriendAction_ShowOptions(char *menu)
{
    void *msgTable;
    int optionCount, optIdx;

    OV_U32_AT(menu, 164) = 0;
    OV_U32_AT(menu, 172) = OV_U32_AT(menu, 164);
    OV_U32_AT(menu, 152) = OV_U32_AT(menu, 168);
    OV_U32_AT(menu, 148) = 0;
    OV_U32_AT(menu, 156) = 1;
    WifiMenu_Panel_DrawBodyText(menu, 0, 0, 0);
    msgTable = MsgTableMgr_GetSlot(0);
    if (!msgTable)
        return;
    WifiMenu_Panel_DrawTitleText(menu, 0, 0, 0);
    optionCount = OV_S32_AT(menu, 152);
    for (optIdx = 0; optIdx < optionCount; optIdx++)
        WifiMenu_Panel_DrawTitleText(menu,
                                     MsgTable_LookupPair(msgTable, 5, g_WifiMenu_FriendActionLabels[optIdx]),
                                     0, OV_U32(optIdx) * 16);
}
