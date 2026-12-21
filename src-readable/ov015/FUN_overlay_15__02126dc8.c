// FUN_overlay_15__02126dc8 - readable. matched: src/ov015/FUN_overlay_15__02126dc8.c
/* Slide numeric keyboard row 0 upward into view. */
#define OV_SELF_02126DC8
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideInRow0(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[4];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 76) {
        WifiPlayA_NumKbdPositionGroup(0, ny);
        return;
    }
    WifiPlayA_NumKbdPositionGroup(0, 76);
    WifiPlayA_NumKbdPositionGroup(1, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideInRow1);
}
