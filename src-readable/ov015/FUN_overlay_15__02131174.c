// FUN_overlay_15__02131174 - readable. matched: src/ov015/FUN_overlay_15__02131174.c
/* Remove scrollbar task, release thumb sprite, and free widget storage. */
#define OV_SELF_02131174
#include "psz_ov015_b.h"

void WifiPlayB_DestroyScrollBar(void) {
    WifiPlayB_DestroyTaskImmediate(0, g_WifiPlayB_ScrollBar[3]);
    WifiPlayB_FreeOamSprite(g_WifiPlayB_ScrollBar[0]);
    WifiPlayB_HeapFreeSlot(&g_WifiPlayB_ScrollBarSlot);
}
