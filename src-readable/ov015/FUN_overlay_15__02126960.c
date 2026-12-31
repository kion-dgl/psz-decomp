// FUN_overlay_15__02126960 - readable. matched: src/ov015/FUN_overlay_15__02126960.c
/* Slide alphanumeric keyboard row 3 downward off screen. */
#define OV_SELF_02126960
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideOutRow3(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 192);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 3, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdSlideOutRow2);
}
