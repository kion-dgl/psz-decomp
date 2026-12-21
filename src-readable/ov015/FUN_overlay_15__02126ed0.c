// FUN_overlay_15__02126ed0 - readable. matched: src/ov015/FUN_overlay_15__02126ed0.c
/* Slide numeric keyboard row 3 upward into view. */
#define OV_SELF_02126ED0
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideInRow3(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[13];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 145) {
        WifiPlayA_NumKbdPositionGroup(3, ny);
        return;
    }
    WifiPlayA_NumKbdPositionGroup(3, 145);
    WifiPlayA_NumKbdPositionGroup(4, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdSlideInRow4);
}
