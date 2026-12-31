// FUN_overlay_15__02125aec - readable. matched: src/ov015/FUN_overlay_15__02125aec.c
/* Slide alphanumeric keyboard row 1 upward into view. */
#define OV_SELF_02125AEC
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideInRow1(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 96);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 103) {
        WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 1, ny);
        return;
    }
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 1, 103);
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 2, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideInRow2);
}
