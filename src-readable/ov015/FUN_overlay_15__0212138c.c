// FUN_overlay_15__0212138c - readable. matched: src/ov015/FUN_overlay_15__0212138c.c
/* Prepare WEP credentials and start asynchronous WCM AP connection. */
#define OV_SELF_0212138C
#define OV015A_V_AT1_MI_CPUCOPY32_1
#define OV015A_V_AT1_MI_CPUCOPY8_2
#define OV015A_V_AT1_MI_CPUFILL8_3
#define OV015A_V_AT1_OS_DISABLEINTERRUPTS_1
#include "psz_ov015_a.h"

int WifiPlayA_WcmStartConnect(const void *first_arg, const void *second_arg, int third_arg) {
    int irq = AT1_OS_DisableInterrupts();
    g_WifiPlayA_WcmDriverState[3] = third_arg;
    if (second_arg)
        AT1_MI_CpuCopy8(second_arg, OV_VPTR(g_WifiPlayA_WcmDriverState[9]), 0x50); else
            AT1_MI_CpuFill8(g_WifiPlayA_WcmDriverState[9], 0, 0x50);
    AT1_MI_CpuCopy32(first_arg, OV_VPTR(g_WifiPlayA_WcmDriverState[8]), 0xc0);
    if (WifiPlayA_WcmWaitIdle() == 1) {
        g_WifiPlayA_WcmDriverState[6] = 8;
        AT1_OS_RestoreInterrupts(irq);
        return 1;
    }
    if (g_WifiPlayA_WcmDriverState[6] == 3 && WCM_ConnectAsync(OV_VPTR(g_WifiPlayA_WcmDriverState[8]), OV_VPTR(g_WifiPlayA_WcmDriverState[9]), g_WifiPlayA_WcmDriverState[3]) == 3) {
        g_WifiPlayA_WcmDriverState[6] = 8;
        AT1_OS_RestoreInterrupts(irq);
        return 1;
    }
    AT1_OS_RestoreInterrupts(irq);
    return 0;
}
