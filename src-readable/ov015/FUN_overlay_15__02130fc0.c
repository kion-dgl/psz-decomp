// FUN_overlay_15__02130fc0 - readable. matched: src/ov015/FUN_overlay_15__02130fc0.c
/* Stop palette upload task and free the palette shadow buffer. */
#define OV_SELF_02130FC0
#include "psz_ov015_b.h"

void WifiPlayB_FreePalBuffer(void) {
    WifiPlayB_DestroyTaskImmediate(1, *g_WifiPlayB_PalMgr);
    WifiPlayB_HeapFreeSlot(&g_WifiPlayB_PalMgrSlot);
}
