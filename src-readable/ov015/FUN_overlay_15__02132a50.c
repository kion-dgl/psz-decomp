// FUN_overlay_15__02132a50 - readable. matched: src/ov015/FUN_overlay_15__02132a50.c
/* Disable and power off WM, remove scan timeout task, and free work buffer. */
#define OV_SELF_02132A50
#include "psz_ov015_b.h"

int WifiPlayB_StopApScan(void) {
    g_WifiPlayB_ApScanCtx[0x1b94] = 1;
    WM_ReadStatus(g_WifiPlayB_ApScanCtx + 5048);
    if (*OV_U16PTR((g_WifiPlayB_ApScanCtx + 5048)) != 2) {
        if (WM_Disable(WifiPlayB_ApScanWmCallback) != 2) return 0;
        do
            WM_ReadStatus(g_WifiPlayB_ApScanCtx + 5048);
        while (*OV_U16PTR((g_WifiPlayB_ApScanCtx + 5048)) != 2);
    }
    if (WM_PowerOff(WifiPlayB_ApScanWmCallback) != 2) return 0;
    if (*OV015B_VPPTR((g_WifiPlayB_ApScanCtx + 7056)))
        WifiPlayB_DestroyTaskImmediate(0, *OV015B_VPPTR((g_WifiPlayB_ApScanCtx + 7056)));
    while (OV015B_AP_SCAN_STOPPING(g_WifiPlayB_ApScanCtx)) {}
    WifiPlayB_HeapFreeSlot(&g_WifiPlayB_ApScanCtxSlot);
    return 1;
}
