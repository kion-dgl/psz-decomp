// FUN_overlay_15__02125704 - readable. matched: src/ov015/FUN_overlay_15__02125704.c
/* Destroy the active status spinner task, sprite, and state. */
#define OV_SELF_02125704
#define OV015A_V_G_WIFIPLAYA_SPINNERSTATE_1
#include "psz_ov015_a.h"

void WifiPlayA_SpinnerDestroy(void) {
    if (g_WifiPlayA_SpinnerState) {
        WifiPlayB_TaskDestroy(0, g_WifiPlayA_SpinnerState[1]);
        WifiPlayB_OamPoolFree(g_WifiPlayA_SpinnerState[0]);
        WifiPlayB_HeapFree(&g_WifiPlayA_SpinnerPtrAddr);
    }
}
