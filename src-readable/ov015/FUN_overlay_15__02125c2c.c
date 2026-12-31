// FUN_overlay_15__02125c2c - readable. matched: src/ov015/FUN_overlay_15__02125c2c.c
/* Slide alphanumeric keyboard bottom row upward and enable input. */
#define OV_SELF_02125C2C
#define OV015A_V_WIFIPLAYA_ALPHAKBDPOSITIONGROUP_1
#define OV015A_V_WIFIPLAYB_SPRITEGETPOS_1
#define OV015A_V_WIFIPLAYB_TASKSETCALLBACK_3
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideInRow4(void *task) {
    int x, y;
    WifiPlayB_SpriteGetPos(OV_VPTR_AT(g_WifiPlayA_AlphaKbdState, 252), 0, &x, &y);
    y -= 12;
    if (y > 170) {
        WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 4, y);
        return;
    }
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 4, 170);
    WifiPlayA_AlphaKbdUpdateCursor();
    WifiPlayB_TaskSetCallback(task, OV_VPTR(WifiPlayA_AlphaKbdUpdateTask));
}
