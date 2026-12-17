// FUN_overlay_15__02125bc0 - readable. matched: src/ov015/FUN_overlay_15__02125bc0.c
/* Slide alphanumeric keyboard row 3 upward into view. */
#define OV_SELF_02125BC0
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideInRow3(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 192);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 147) {
        WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 3, ny);
        return;
    }
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 3, 147);
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 4, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideInRow4);
}
