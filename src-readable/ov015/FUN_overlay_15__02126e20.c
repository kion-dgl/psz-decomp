// FUN_overlay_15__02126e20 - readable. matched: src/ov015/FUN_overlay_15__02126e20.c
/* Slide numeric keyboard row 1 upward into view. */
#define OV_SELF_02126E20
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideInRow1(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[7];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 99) {
        WifiPlayA_NumKbdPositionGroup(1, ny);
        return;
    }
    WifiPlayA_NumKbdPositionGroup(1, 99);
    WifiPlayA_NumKbdPositionGroup(2, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideInRow2);
}
