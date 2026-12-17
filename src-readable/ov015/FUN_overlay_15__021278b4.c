// FUN_overlay_15__021278b4 - readable. matched: src/ov015/FUN_overlay_15__021278b4.c
/* Free all numeric keyboard sprites, canvases, and state memory. */
#define OV_SELF_021278B4
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_3
#define OV015A_V_WIFIPLAYB_TASKDESTROYSELF_2
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdCleanupTask(unsigned int value) {
    int i;
    WifiPlayB_TaskDestroySelf(0, value);
    for (i = 0; i < 4; i++) {
        WifiPlayB_SpriteDestroy(g_WifiPlayA_NumKbdState[18+i]);
        WifiPlayB_CanvasDestroy(g_WifiPlayA_NumKbdState[i]);
    }
    for (i = 0; i < 2; i++) WifiPlayB_SpriteDestroy(g_WifiPlayA_NumKbdState[16+i]);
    for (i = 0; i < 2; i++) WifiPlayB_OamPoolFree(g_WifiPlayA_NumKbdState[14+i]);
    for (i = 0; i < 10; i++) WifiPlayB_OamPoolFree(g_WifiPlayA_NumKbdState[4+i]);
    WifiPlayB_HeapFree(OV_PTR(void **, &g_WifiPlayA_NumKbdPtrAddr));
}
