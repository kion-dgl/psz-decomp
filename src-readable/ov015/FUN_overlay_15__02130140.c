// FUN_overlay_15__02130140 - readable. matched: src/ov015/FUN_overlay_15__02130140.c
/* Transfer the pressed palette row for the active connection-detail item. */
#define OV_SELF_02130140
#include "psz_ov015_b.h"

void WifiPlayB_FlashDetailMenuItem(void) {
    struct WifiPlayB_02130140_B4 table = g_WifiPlayB_DetailPalIndices;
    int v = table.b[g_WifiPlayB_DetailMenuCtx.idx];
    WifiPlayB_QueuePalSlotTransfer(g_WifiPlayB_DetailMenuCtx.ptr, v, v);
}
