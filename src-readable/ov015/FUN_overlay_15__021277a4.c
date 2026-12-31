// FUN_overlay_15__021277a4 - readable. matched: src/ov015/FUN_overlay_15__021277a4.c
/* Slide numeric keyboard row 3 downward off screen. */
#define OV_SELF_021277A4
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideOutRow3(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[13];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_NumKbdPositionGroup(3, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideOutRow2);
}
