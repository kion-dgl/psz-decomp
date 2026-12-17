// FUN_overlay_15__02133bec - readable. matched: src/ov015/FUN_overlay_15__02133bec.c
/* Atomically snapshot child bitmasks and return status code 0..6 for AID. */
#define OV_SELF_02133BEC
#include "psz_ov015_b.h"

int WifiPlayB_MbGetChildStatus(int aid) {
    unsigned short masks[7];
    int irq = AT1_OS_DisableInterrupts();
    unsigned short bit = 1 << aid;

    if ((g_WifiPlayB_MbParentCtx[1] & bit) == 0) {
        AT1_OS_RestoreInterrupts(irq);
        return 0;
    }
    AT1_MI_CpuCopy8(g_WifiPlayB_MbParentCtx, masks, 0x0e);
    AT1_OS_RestoreInterrupts(irq);
    if (masks[2] & bit)
        return 2;
    if (masks[3] & bit)
        return 3;
    if (masks[4] & bit)
        return 4;
    if (masks[5] & bit)
        return 5;
    if (masks[6] & bit)
        return 6;
    return 1;
}
