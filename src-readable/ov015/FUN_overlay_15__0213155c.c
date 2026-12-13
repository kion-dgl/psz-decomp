// FUN_overlay_15__0213155c - readable. matched: src/ov015/FUN_overlay_15__0213155c.c
/* Wait for WM channel state completion and free the wireless work buffer. */
#define OV_SELF_0213155C
#include "psz_ov015_b.h"

void WifiPlayB_WaitAndFreeWmWork(void) {
    if (g_WifiPlayB_WmTempWork) {
        while (WM_GetAllowedChannel() != 32768) {}
        WifiPlayB_HeapFreeSlot(&g_WifiPlayB_WmTempWorkSlot);
    }
}
