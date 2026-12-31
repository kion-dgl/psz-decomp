// FUN_overlay_15__021336c8 - readable. matched: src/ov015/FUN_overlay_15__021336c8.c
/* Send MB accept response for child AID, or clear child slot masks on failure. */
#define OV_SELF_021336C8
#include "psz_ov015_b.h"

void WifiPlayB_MbAcceptChildEntry(int aid) {
    if (MB_CommResponseRequest(aid, 1) == 0) {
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
    }
}
