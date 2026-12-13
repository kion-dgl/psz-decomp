// FUN_overlay_15__02136a08 - readable. matched: src/ov015/FUN_overlay_15__02136a08.c
/* Return 1 if stylus is currently held inside rect while lid is open. */
#define OV_SELF_02136A08
#include "psz_ov015_b.h"

int WifiPlayB_IsTouchHeldInRect(const unsigned short *rect) {
    WifiPlayB_02136A08_Touch_02136a08 *input;
    unsigned int x, y;
    if (((*OV015B_REG_EXTKEYIN_PTR) & 0x8000) >> 15)
        return 0;
    input = g_WifiPlayB_InputMgr[1];
    if (!input->active)
        return 0;
    x = input->x;
    if (rect[0] > x)
        return 0;
    if (rect[2] < x)
        return 0;
    y = input->y;
    if (rect[1] > y)
        return 0;
    if (rect[3] < y)
        return 0;
    return 1;
}
