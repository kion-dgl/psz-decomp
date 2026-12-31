// FUN_overlay_15__02125a84 - readable. matched: src/ov015/FUN_overlay_15__02125a84.c
/* Slide alphanumeric keyboard row 0 upward into view. */
#define OV_SELF_02125A84
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideInRow0(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 48);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny -= 12;
    y = ny;
    if (ny > 81) {
        WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 0, ny);
        return;
    }
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 0, 81);
    WifiPlayA_AlphaKbdPositionGroup(g_WifiPlayA_AlphaKbdState[0x11d], 1, 192);
    WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideInRow1);
}
