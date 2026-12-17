// FUN_overlay_10__02120c20 - readable. matched: src/ov010/FUN_overlay_10__02120c20.c
/* Update the top-screen status panel title and prompt message for the current Friend Code phase. */
#define OV_SELF_02120C20
#include "psz_ov010.h"

void WifiMenu_FcInput_RefreshPrompt(WifiMenuFcInput *fcInput)
{
    void *msgTable = MsgTableMgr_GetSlot(0);
    char *statusPanel;

    if (msgTable) {
        statusPanel = OV_CPTR(WifiMenu_StatusPanel_GetInstance());
        if (statusPanel) {
            OV_S32_AT(statusPanel, 148) = g_WifiMenu_FcPromptModes[fcInput->phase];
            WifiMenu_StatusPanel_SetTitle(statusPanel, MsgTable_LookupPair(msgTable, 5, 2));
            WifiMenu_StatusPanel_SetBody(
                statusPanel, MsgTable_LookupPair(msgTable, 6, g_WifiMenu_FcPromptMsgIds[fcInput->phase]));
        }
    }
}
