// FUN_overlay_10__02121bb8 - readable. matched: src/ov010/FUN_overlay_10__02121bb8.c
/* Populate the sub-screen info card with the local player's nickname and 12-digit Friend Code. */
#define OV_SELF_02121BB8
#include "psz_ov010.h"

void WifiMenu_InfoCard_ShowLocal(char *card)
{
    /* note: C89 local declarations preserve exact stack frame layout */
    char digitBuf[13];
    unsigned short formattedCode[17];
    void *msgTable;
    unsigned int isEmptyName;

    TextBoxCanvas_ClearSurface(card + 12, 0);
    TextBoxCanvas_ClearSurface(card + 72, 0);
    OV_U32_AT(card, 132) |= 1;
    isEmptyName = (*WifiRoster_GetStatusBlockPtr() == 0);
    if (!isEmptyName)
        TextLayer_DrawWideStr(card + 12, WifiRoster_GetStatusBlockPtr(), 100, 0, 2);
    else {
        msgTable = MsgTableMgr_GetSlot(0);
        if (msgTable)
            TextLayer_DrawControlStr(card + 12, MsgTable_LookupPair(msgTable, 6, 0), 0, 0, 2);
    }
    if (FriendMgr_BuildLocalFriendData(digitBuf)) {
        WifiMenu_InfoCard_FormatCode(card, formattedCode, OV_PTR(const signed char *, digitBuf));
        TextLayer_DrawWideStr(card + 72, formattedCode, 100, 0, 2);
        OV_U32_AT(card, 132) |= 2;
    } else {
        msgTable = MsgTableMgr_GetSlot(0);
        if (msgTable)
            TextLayer_DrawControlStr(card + 72, MsgTable_LookupPair(msgTable, 6, 1), 100, 0, 2);
        OV_U32_AT(card, 132) &= ~2u;
    }
}
