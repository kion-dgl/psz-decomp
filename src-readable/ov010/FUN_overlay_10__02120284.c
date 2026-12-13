// FUN_overlay_10__02120284 - readable. matched: src/ov010/FUN_overlay_10__02120284.c
/* Update the status panel's body message, adding the confirmation prompt line in mode 2. */
#define OV_SELF_02120284
#include "psz_ov010.h"

void WifiMenu_StatusPanel_SetBody(int *panel, void *bodyText)
{
    void *msgTable = MsgTableMgr_GetSlot(1);

    if (bodyText && msgTable) {
        WifiMenu_Panel_DrawBodyText(panel, 0, 0, 0);
        if (panel[37] == 1)
            WifiMenu_Panel_DrawCenteredBody(panel, bodyText, 0);
        else if (panel[37] == 2) {
            WifiMenu_Panel_DrawBodyText(panel, bodyText, 100, 0);
            WifiMenu_Panel_DrawBodyText(panel, MsgTable_LookupPair(msgTable, 2, 2), 100, 51);
        }
    }
}
