// FUN_overlay_15__02132d28 - readable. matched: src/ov015/FUN_overlay_15__02132d28.c
/* After scan timeout, classify discovered peers, notify callback, and finish. */
#define OV_SELF_02132D28
#include "psz_ov015_b.h"

void WifiPlayB_ApScanTimeoutTask(void *arg)
{
    unsigned long long now = OS_GetTick();
    unsigned char *cfg = g_WifiPlayB_ApScanCtx;
    int has_zero, has_one, i;
    unsigned char *slot, *cur;
    if (now < *OV_U64PTR(cfg + 7048) + 1570968ULL)
        return;
    has_zero = 0;
    has_one = 0;
    i = 0;
    slot = cfg + 4864;
    cur = cfg;
    for (; i < 16; i++, slot += 7, cur += 7) {
        if (CRT_MemCmp(slot, g_WifiPlayB_ZeroMacAddr, 6)) {
            if (cur[0x1306])
                has_one = 1;
            else
                has_zero = 1;
        }
    }
    if (has_one && has_zero) {
        WifiPlayBApScanCbFn cb = OV015B_SCAN_CB_AT(cfg, 4976);
        if (cb) cb(2);
    } else if (has_one) {
        WifiPlayBApScanCbFn cb = OV015B_SCAN_CB_AT(cfg, 4976);
        if (cb) cb(1);
    } else if (has_zero == 0) {
        WifiPlayBApScanCbFn cb = OV015B_SCAN_CB_AT(cfg, 4976);
        if (cb) cb(0);
    }
    *OV015B_VPPTR(g_WifiPlayB_ApScanCtx + 7056) = 0;
    g_WifiPlayB_ApScanCtx[0x1b96] = 1;
    WifiPlayB_QueueTaskRemoval(0, arg);
}
