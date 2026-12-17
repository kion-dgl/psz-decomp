// FUN_overlay_15__02130ce4 - readable. matched: src/ov015/FUN_overlay_15__02130ce4.c
/* Stop music, play cancel SFX, and enter transfer-scan exit when canceled. */
#define OV_SELF_02130CE4
#include "psz_ov015_b.h"

void WifiPlayB_HandleTransferScanCancel(void) {
    if(!g_WifiPlayB_TransferScanState&&!WifiPlayB_GetMenuDecision()) {
        g_WifiPlayB_TransferScanState=2;
        WifiPlayB_StopSfx();
        WifiPlayB_PlaySfx(7);
        WifiPlayB_SetNextSceneProc(OV_U32(g_WifiPlayB_TransferExitThumbAddr));
    }
}
