// FUN_overlay_15__02127758 - readable. matched: src/ov015/FUN_overlay_15__02127758.c
/* Slide numeric keyboard row 4 downward off screen. */
#define OV_SELF_02127758
#define OV015A_V_G_WIFIPLAYA_NUMKBDSTATE_3
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideOutRow4(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *WifiPlayB_SpriteGetOam(g_WifiPlayA_NumKbdState[16], 0);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_NumKbdPositionGroup(4, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideOutRow3);
}
