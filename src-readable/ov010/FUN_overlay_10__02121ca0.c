// FUN_overlay_10__02121ca0 - readable. matched: src/ov010/FUN_overlay_10__02121ca0.c
/* Populate the sub-screen info card with an active friend roster entry's nickname and Friend Code. */
#define OV_SELF_02121CA0
#include "psz_ov010.h"

void WifiMenu_InfoCard_ShowFriend(char *card, int activeOrdinal)
{
    /* note: C89 local declarations preserve exact stack frame layout */
    char digitBuf[13];
    unsigned short formattedCode[17];
    char *friendRecord;
    int hasCode;

    TextBoxCanvas_ClearSurface(card + 12, 0);
    TextBoxCanvas_ClearSurface(card + 72, 0);
    OV_U32_AT(card, 132) &= ~1u;
    hasCode = 0;
    friendRecord = WifiRoster_GetActiveRecordByOrdinal(activeOrdinal);
    if (friendRecord) {
        unsigned int isEmptyName = (OV_U16_AT(friendRecord, 16) == 0);
        if (!isEmptyName)
            TextLayer_DrawWideStr(card + 12, OV_OFF_T(unsigned short, friendRecord, 16), 100, 0, 2);
        if (OV_U64_AT(friendRecord, 8)) {
            DWC_FriendKeyToData(digitBuf, OV_U64_AT(friendRecord, 8));
            WifiMenu_InfoCard_FormatCode(card, formattedCode, OV_PTR(const signed char *, digitBuf));
            TextLayer_DrawWideStr(card + 72, formattedCode, 100, 0, 2);
            hasCode = 1;
            OV_U32_AT(card, 132) |= 2;
        }
    }
    if (MsgTableMgr_GetSlot(0) && !hasCode)
        OV_U32_AT(card, 132) &= ~2u;
}
