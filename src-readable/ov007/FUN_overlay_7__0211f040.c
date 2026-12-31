// FUN_overlay_7__0211f040 - readable. matched: src/ov007/FUN_overlay_7__0211f040.c
/* Clear detail canvases and draw the selected roster entry's wide name and formatted friend code. */
#define OV_SELF_0211F040
#include "psz_ov007.h"

void ResultScreen_DetailPanelShowEntry(char *panel, int entry_id)
{
    char code_ascii[13];
    unsigned short code_wide[17];
    char *record;

    TextBoxCanvas_ClearSurface(panel + 8, 0);
    TextBoxCanvas_ClearSurface(panel + 68, 0);
    record = ResultScreen_GetRosterRecord(entry_id);
    if (record) {
        if (OV007_ENUM_TEST(OV_U16_AT(record, 16) == 0) == 0)
            TextLayer_DrawWideStr(panel + 8, OV_OFF_T(unsigned short, record, 16), 100, 0, 2);
        {
            unsigned long long friend_key = OV_U64_AT(record, 8);
            if (friend_key) {
                DWC_FriendKeyToData(code_ascii, friend_key);
                ResultScreen_FormatFriendCodeWide(panel, code_wide, OV_PTR(const signed char *, code_ascii));
                TextLayer_DrawWideStr(panel + 68, code_wide, 100, 0, 2);
            }
        }
    }
    MsgTableMgr_GetSlot(0);
}
