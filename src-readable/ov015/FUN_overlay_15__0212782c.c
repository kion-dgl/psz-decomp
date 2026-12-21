// FUN_overlay_15__0212782c - readable. matched: src/ov015/FUN_overlay_15__0212782c.c
/* Slide numeric keyboard row 1 downward off screen. */
#define OV_SELF_0212782C
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideOutRow1(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[7];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_NumKbdPositionGroup(1, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideOutRow0);
}
