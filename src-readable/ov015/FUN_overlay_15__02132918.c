// FUN_overlay_15__02132918 - readable. matched: src/ov015/FUN_overlay_15__02132918.c
/* Allocate WM scan work, initialize WM, configure beacon scan, and start poll. */
#define OV_SELF_02132918
#include "psz_ov015_b.h"

int WifiPlayB_StartApScan(void *cb)
{
    unsigned short user[42];
    unsigned long long tick;

    g_WifiPlayB_ApScanCtx = (struct WifiPlayB_02132918_Work *)WifiPlayB_HeapCalloc(0x1ba0, 0x20);
    g_WifiPlayB_ApScanCtx->cb = cb;
    tick = OS_GetTick();
    g_WifiPlayB_ApScanCtx->tick = tick;

    if (WM_Initialize(OV015B_VOL_WORK_PTR(g_WifiPlayB_ApScanCtx), WifiPlayB_ApScanWmCallback, 3) == 2) {
        do { WM_ReadStatus(&g_WifiPlayB_ApScanCtx->state); } while (g_WifiPlayB_ApScanCtx->state != 2);

        g_WifiPlayB_ApScanCtx->cfg = g_WifiPlayB_WmScanParamTemplate;
        OV015B_VOL_VPTR(g_WifiPlayB_ApScanCtx->cfg.buf) = g_WifiPlayB_ApScanCtx->buf;
        g_WifiPlayB_ApScanCtx->cfg.tgid = WM_GetDispersionScanPeriod();
        OS_GetOwnerInfo(user);
        AT1_MI_CpuCopy8(g_WifiPlayB_ScanServiceMagic, g_WifiPlayB_ApScanCtx->cfg.name, 8);
        g_WifiPlayB_ApScanCtx->cfg.flag = 1;
        AT1_MI_CpuCopy8(&user[2], g_WifiPlayB_ApScanCtx->cfg.user, user[13] * 2);
        if (WifiPlayB_BeginWmScanEx()) {
            g_WifiPlayB_ApScanCtx->task =
                WifiPlayB_SpawnTask(0, WifiPlayB_ApScanTimeoutTask, 0, 0x78);
            return 1;
        }
    }
    WifiPlayB_HeapFreeSlot(&g_WifiPlayB_ApScanCtxSlot);
    return 0;
}
