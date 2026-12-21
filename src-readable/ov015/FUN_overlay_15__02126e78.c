// FUN_overlay_15__02126e78 - readable. matched: src/ov015/FUN_overlay_15__02126e78.c
/* Slide numeric keyboard row 2 upward into view. */
#define OV_SELF_02126E78
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideInRow2(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[10];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 122) {
        WifiPlayA_NumKbdPositionGroup(2, ny);
        return;
    }
    WifiPlayA_NumKbdPositionGroup(2, 122);
    WifiPlayA_NumKbdPositionGroup(3, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideInRow3);
}
