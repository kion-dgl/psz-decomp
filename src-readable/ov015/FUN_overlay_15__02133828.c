// FUN_overlay_15__02133828 - readable. matched: src/ov015/FUN_overlay_15__02133828.c
/* Enter download state and trigger download or disconnect for each child AID. */
#define OV_SELF_02133828
#include "psz_ov015_b.h"

void WifiPlayB_MbBeginAllDownloads(void) {
    unsigned short aid;

    WifiPlayB_MbSetState(3);
    for (aid = 1; aid < 16; aid++) {
        if ((g_WifiPlayB_MbParentCtx[1] & (1 << aid)) && (g_WifiPlayB_MbParentCtx[2] & (1 << aid)) == 0) {
            if ((g_WifiPlayB_MbParentCtx[3] & (1 << aid)) == 0) {
                unsigned short mask = ~(1 << aid);
                int irq = AT1_OS_DisableInterrupts();
                g_WifiPlayB_MbParentCtx[1] &= mask;
                g_WifiPlayB_MbParentCtx[2] &= mask;
                g_WifiPlayB_MbParentCtx[3] &= mask;
                g_WifiPlayB_MbParentCtx[4] &= mask;
                g_WifiPlayB_MbParentCtx[5] &= mask;
                g_WifiPlayB_MbParentCtx[6] &= mask;
                AT1_OS_RestoreInterrupts(irq);
                MBi_ClearChildSlot(aid);
            } else
                WifiPlayB_MbAllowChildDownload(aid);
        }
    }
}
