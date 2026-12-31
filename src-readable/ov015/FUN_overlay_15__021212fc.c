// FUN_overlay_15__021212fc - readable. matched: src/ov015/FUN_overlay_15__021212fc.c
/* Trigger asynchronous WCM disconnection under IRQ lock. */
#define OV_SELF_021212FC
#define OV015A_V_AT1_OS_RESTOREINTERRUPTS_2
#include "psz_ov015_a.h"

int WifiPlayA_WcmDisconnect(void) {
    unsigned int irq=AT1_OS_DisableInterrupts();
    if(g_WifiPlayA_WcmDriverState[6]==7 && WCM_DisconnectAsync()==3) {
        g_WifiPlayA_WcmDriverState[6]=4;
        AT1_OS_RestoreInterrupts(irq);
        return 1;
    }
    AT1_OS_RestoreInterrupts(irq);
    return 0;
}
