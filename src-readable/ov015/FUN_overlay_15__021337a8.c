// FUN_overlay_15__021337a8 - readable. matched: src/ov015/FUN_overlay_15__021337a8.c
/* Send MB download-start response for child AID and advance slot bitmask. */
#define OV_SELF_021337A8
#include "psz_ov015_b.h"

void WifiPlayB_MbAllowChildDownload(int aid) {
    if (MB_CommResponseRequest(aid, 2) == 0) {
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
    } else {
        int irq = AT1_OS_DisableInterrupts();
        g_WifiPlayB_MbParentCtx[3] &= ~(1 << aid);
        g_WifiPlayB_MbParentCtx[4] |= (1 << aid);
        AT1_OS_RestoreInterrupts(irq);
    }
}
