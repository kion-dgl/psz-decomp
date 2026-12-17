// FUN_overlay_10__02121994 - readable. matched: src/ov010/FUN_overlay_10__02121994.c
/* Exit the profile menu immediately if unmodified, or show the saving notice when roster is dirty. */
#define OV_SELF_02121994
#include "psz_ov010.h"

int WifiMenu_ProfileMenu_Cancel(int *menu, WifiMenuEvent *outEvent)
{
    void *noticeText;

    if (menu[40] == 1)
        return 0;
    if (!WifiMenu_IsRosterDirty()) {
        outEvent->type = 11;
        outEvent->kind = 3;
        return 1;
    }
    menu[40] = 1;
    menu[38] = 0;
    menu[37] = 0;
    noticeText = MsgTableMgr_LookupEntry(0, 0, 6);
    WifiMenu_Panel_DrawTitleText(menu, 0, 0, 0);
    WifiMenu_Panel_DrawCenteredBody(menu, noticeText, 0);
    return 1;
}
