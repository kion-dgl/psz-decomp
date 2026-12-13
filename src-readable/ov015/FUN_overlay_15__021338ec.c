// FUN_overlay_15__021338ec - readable. matched: src/ov015/FUN_overlay_15__021338ec.c
/* Send MB boot request to all ready children and transition to booting/error. */
#define OV_SELF_021338EC
#include "psz_ov015_b.h"

void WifiPlayB_MbRequestBootAll(void) {
    unsigned short active = 0;
    unsigned short i;

    for (i = 1; i < 16; i++) {
        if (g_WifiPlayB_MbParentCtx[5] & (1 << i)) {
            if (MB_CommResponseRequest(i, 3) == 0) {
                unsigned short inv = ~(1 << i);
                int irq = AT1_OS_DisableInterrupts();
                g_WifiPlayB_MbParentCtx[1] &= inv;
                g_WifiPlayB_MbParentCtx[2] &= inv;
                g_WifiPlayB_MbParentCtx[3] &= inv;
                g_WifiPlayB_MbParentCtx[4] &= inv;
                g_WifiPlayB_MbParentCtx[5] &= inv;
                g_WifiPlayB_MbParentCtx[6] &= inv;
                AT1_OS_RestoreInterrupts(irq);
                MBi_ClearChildSlot(i);
            } else
                active |= 1 << i;
        }
    }
    if (active == 0)
        WifiPlayB_MbSetState(7);
    else
        WifiPlayB_MbSetState(4);
}
