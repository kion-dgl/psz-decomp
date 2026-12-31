// FUN_overlay_15__02130a48 - readable. matched: src/ov015/FUN_overlay_15__02130a48.c
/* Play confirm/cancel SFX, mark reset confirmation, and start exit proc. */
#define OV_SELF_02130A48
#include "psz_ov015_b.h"

void WifiPlayB_HandleResetConfirmChoice(void) {
    switch (WifiPlayB_GetMenuDecision()) {
    case 0:
        WifiPlayB_PlaySfx(7);
        break;
    case 1:
        WifiPlayB_PlaySfx(6);
        g_WifiPlayB_ResetConfirmed = 1;
        break;
    default:
        return;
    }
    WifiPlayB_SetNextSceneProc(WifiPlayB_ResetConfirmExitProc);
}
