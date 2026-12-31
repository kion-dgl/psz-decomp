// FUN_overlay_15__02126a4c - readable. matched: src/ov015/FUN_overlay_15__02126a4c.c
/* Slide alphanumeric keyboard row 0 downward and trigger cleanup. */
#define OV_SELF_02126A4C
#include "psz_ov015_a.h"

void WifiPlayA_AlphaKbdSlideOutRow0(void *task) {
    OvVs32 x;
    OvVs32 y;
    unsigned char *base = g_WifiPlayA_AlphaKbdState;
    unsigned int packed = *OV015A_U32P_AT(base, 48);
    int ny;
    x = (packed & 0x01ff0000) >> 16;
    ny = packed & 0xff;
    y = ny;
    ny += 12;
    y = ny;
    WifiPlayA_AlphaKbdPositionGroup(base[0x11d], 0, ny);
    if (y >= 192)
        WifiPlayB_TaskSetCallback(task, WifiPlayA_AlphaKbdCleanupTask);
}
