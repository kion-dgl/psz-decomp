// FUN_overlay_15__02125b54 - readable. matched: src/ov015/FUN_overlay_15__02125b54.c
/* Slide alphanumeric keyboard row 2 upward into view. */
#define OV_SELF_02125B54
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideInRow2(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 144);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 125) {
        WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 2, ny);
        return;
    }
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 2, 125);
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 3, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideInRow3);
}
