// FUN_overlay_15__02126908 - readable. matched: src/ov015/FUN_overlay_15__02126908.c
/* Slide alphanumeric keyboard row 4 downward off screen. */
#define OV_SELF_02126908
#define OV015A_V_WIFIPLAYA_ALPHAKBDPOSITIONGROUP_1
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideOutRow4(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *WifiPlayB_SpriteGetOam(OV_VPTR_AT(g_WifiPlayA_AlphaKbdState, 252), 0);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 4, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideOutRow3);
}
