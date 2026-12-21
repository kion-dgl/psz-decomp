// FUN_overlay_15__021277e8 - readable. matched: src/ov015/FUN_overlay_15__021277e8.c
/* Slide numeric keyboard row 2 downward off screen. */
#define OV_SELF_021277E8
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideOutRow2(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[10];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_NumKbdPositionGroup(2, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideOutRow1);
}
