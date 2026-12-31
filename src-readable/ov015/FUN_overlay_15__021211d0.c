// FUN_overlay_15__021211d0 - readable. matched: src/ov015/FUN_overlay_15__021211d0.c
/* Configure BSSID/SSID filter parameters and start a WCM AP scan. */
#define OV_SELF_021211D0
#define OV015A_V_AT1_OS_RESTOREINTERRUPTS_1
#define OV015A_V_G_WIFIPLAYA_WCMDRIVERSTATE_1
#define OV015A_V_WCM_SEARCHINDEXED_1
#include "psz_ov015_a.h"

int WifiPlayA_WcmStartSearch(const unsigned char *address, const unsigned char *name,
    int length, unsigned int option)
{
    unsigned int irq = AT1_OS_DisableInterrupts();
    int i;
    g_WifiPlayA_WcmDriverState[1] = option;
    if (address) {
        for (i = 0; i < 6; i++) g_WifiPlayA_WcmScanBssid[i] = *address++;
        g_WifiPlayA_WcmDriverState[4] = (unsigned int)g_WifiPlayA_WcmScanBssid;
    } else {
        AT1_MI_CpuFill8(g_WifiPlayA_WcmScanBssid, 255, 6);
        g_WifiPlayA_WcmDriverState[4] = (unsigned int)g_WifiPlayA_WcmScanParamA;
    }
    if (name && length > 0 && length <= 32) {
        for (i = 0; i < length; i++) g_WifiPlayA_WcmScanSsid[i] = *name++;
        for (; i < 32; i++) g_WifiPlayA_WcmScanSsid[i] = 0;
        g_WifiPlayA_WcmDriverState[5] = (unsigned int)g_WifiPlayA_WcmScanSsid;
    } else {
        AT1_MI_CpuFill8(g_WifiPlayA_WcmScanSsid, 255, 32);
        g_WifiPlayA_WcmDriverState[5] = (unsigned int)g_WifiPlayA_WcmScanParamB;
    }
    if (g_WifiPlayA_WcmDriverState[6] == 3) {
        if (WCM_SearchIndexed(OV_VPTR(g_WifiPlayA_WcmDriverState[4]), OV_VPTR(g_WifiPlayA_WcmDriverState[5]), g_WifiPlayA_WcmDriverState[1]) == 3) {
            g_WifiPlayA_WcmDriverState[6] = 6;
            AT1_OS_RestoreInterrupts(irq);
            return 1;
        }
    } else if (WifiPlayA_WcmWaitIdle() == 1) {
        g_WifiPlayA_WcmDriverState[6] = 6;
        AT1_OS_RestoreInterrupts(irq);
        return 1;
    }
    AT1_OS_RestoreInterrupts(irq);
    return 0;
}
