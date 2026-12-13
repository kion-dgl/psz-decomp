// FUN_overlay_15__0212f664 - readable. matched: src/ov015/FUN_overlay_15__0212f664.c
/* Process confirmed or canceled slot-select action and transition scene. */
#define OV_SELF_0212F664
#include "psz_ov015_b.h"

void WifiPlayB_HandleSlotSelectChoice(void)
{
    unsigned char sel;
    int slot;

    switch (WifiPlayB_GetMenuDecision()) {
    case 0:
        switch (WifiPlayB_GetUtilityReturnCode()) {
        case 0:
            WifiPlayB_PlaySfx(7);
            g_WifiPlayB_SlotMenuCtx.owner[0x1d] = 2;
            break;
        case 1:
            WifiPlayB_HideMenuCursor();
            WifiPlayB_SetNextSceneProc(WifiPlayB_MainMenuSceneEntry);
            return;
        }
        break;
    case 1:
        g_WifiPlayB_SlotMenuCtx.owner[0x1d] = 1;
        sel = g_WifiPlayB_SlotMenuCtx.sel;
        if (sel >= 4) {
            slot = sel - 4;
            if (WifiPlayB_GetProfileSlotStatus(slot) == 0xff) {
                WifiPlayB_PlaySfx(9);
                WifiPlayB_ClearMenuDecision(-1);
                return;
            }
            WifiPlayB_PlaySfx(6);
            WifiPlayB_OpenPopupDialog(
                70, 0, 1,
                g_WifiPlayB_SlotEraseMsgIds[WifiPlayB_GetUtilityRegion()],
                slot + 1);
            WifiPlayB_HighlightSlotEraseBtn();
            WifiPlayB_HideMenuCursor();
            WifiPlayB_SetNextSceneProc(WifiPlayB_SlotEraseDialogProc);
            return;
        }
        if (sel <= 2)
            WifiPlayB_LoadProfileSlot(sel);
        WifiPlayB_PlaySfx(6);
        WifiPlayB_HighlightSelectedSlot();
        break;
    default:
        return;
    }
    WifiPlayB_SetNextSceneProc(WifiPlayB_SlotMenuExitProc);
}
