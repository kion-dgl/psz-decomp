// FUN_overlay_15__02133728 - readable. matched: src/ov015/FUN_overlay_15__02133728.c
/* Send MB reject response for child AID and clear pending entry masks. */
#define OV_SELF_02133728
#include "psz_ov015_b.h"

void WifiPlayB_MbRejectChildEntry(int aid) {
    if (MB_CommResponseRequest(aid, 0) == 0) {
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
        g_WifiPlayB_MbParentCtx[2] &= ~(1 << aid);
        g_WifiPlayB_MbParentCtx[1] &= ~(1 << aid);
        AT1_OS_RestoreInterrupts(irq);
    }
}
