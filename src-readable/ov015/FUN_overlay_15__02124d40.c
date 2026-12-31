// FUN_overlay_15__02124d40 - readable. matched: src/ov015/FUN_overlay_15__02124d40.c
/* Destroy the busy-indicator task, sprite, and state object. */
#define OV_SELF_02124D40
#define OV015A_V_G_WIFIPLAYA_BUSYICONSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_BusyIconDestroy(void) {
    WifiPlayB_TaskDestroy(1, g_WifiPlayA_BusyIconState[0]);
    WifiPlayB_OamPoolFree(g_WifiPlayA_BusyIconState[1]);
    WifiPlayB_HeapFree(&g_WifiPlayA_BusyIconPtrAddr);
}
