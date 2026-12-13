// FUN_overlay_15__021269b0 - readable. matched: src/ov015/FUN_overlay_15__021269b0.c
/* Slide alphanumeric keyboard row 2 downward off screen. */
#define OV_SELF_021269B0
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideOutRow2(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 144);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 2, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideOutRow1);
}
