// FUN_overlay_15__0212ff30 - readable. matched: src/ov015/FUN_overlay_15__0212ff30.c
/* Play SFX, highlight selected detail item on confirm, and start exit proc. */
#define OV_SELF_0212FF30
#include "psz_ov015_b.h"

void WifiPlayB_HandleDetailMenuChoice(void) {
    switch (WifiPlayB_GetMenuDecision()) {
    case 0:
        WifiPlayB_PlaySfx(7);
        break;
    case 1:
        WifiPlayB_PlaySfx(6);
        WifiPlayB_FlashDetailMenuItem();
        g_WifiPlayB_DetailMenuCtx[2] = 1;
        break;
    default:
        return;
    }
    WifiPlayB_SetNextSceneProc(WifiPlayB_DetailMenuExitProc);
}
