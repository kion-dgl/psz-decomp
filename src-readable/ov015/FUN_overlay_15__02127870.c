// FUN_overlay_15__02127870 - readable. matched: src/ov015/FUN_overlay_15__02127870.c
/* Slide numeric keyboard row 0 downward and trigger cleanup. */
#define OV_SELF_02127870
#include "psz_ov015_a.h"

void WifiPlayA_NumKbdSlideOutRow0(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned int packed = *g_WifiPlayA_NumKbdState[4];
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_NumKbdPositionGroup(0, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_NumKbdCleanupTask);
}
