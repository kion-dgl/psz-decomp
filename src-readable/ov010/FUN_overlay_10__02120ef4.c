// FUN_overlay_10__02120ef4 - readable. matched: src/ov010/FUN_overlay_10__02120ef4.c
/* Refresh the status panel title and prompt text for the nickname screen's mode and state. */
#define OV_SELF_02120EF4
#include "psz_ov010.h"

void WifiMenu_NameEntry_RefreshPrompt(WifiMenuNameEntry *screen)
{
    void *msgTable;
    int *statusPanel;

    if (screen->mode >= 3 || screen->state >= 2)
        return;
    msgTable = MsgTableMgr_GetSlot(0);
    if (!msgTable)
        return;
    statusPanel = OV_PTR(int *, WifiMenu_StatusPanel_GetInstance());
    if (!statusPanel)
        return;
    statusPanel[37] = g_WifiMenu_NameEntryPromptModes[screen->state];
    WifiMenu_StatusPanel_SetTitle(statusPanel,
                                  MsgTable_LookupPair(msgTable, 5, g_WifiMenu_NameEntryTitleMsgIds[screen->mode]));
    WifiMenu_StatusPanel_SetBody(
        statusPanel, MsgTable_LookupPair(msgTable, 6, g_WifiMenu_NameEntryDescMsgIds[screen->mode][screen->state]));
}
