// FUN_overlay_15__02136ac8 - readable. matched: src/ov015/FUN_overlay_15__02136ac8.c
/* Return 1 if stylus repeat fired inside rect while lid is open. */
#define OV_SELF_02136AC8
#include "psz_ov015_b.h"

int WifiPlayB_IsTouchRepInRect(const unsigned short *rect) {
    struct WifiPlayB_02136AC8_Input *input;
    unsigned int x, y;
    if (((*OV015B_REG_EXTKEYIN_PTR) & 0x8000) >> 15) return 0;
    input = g_WifiPlayB_InputMgr.input;
    if (!input->b2) return 0;
    x = input->w[20];
    if (rect[0] > x) return 0;
    if (rect[2] < x) return 0;
    y = input->w[21];
    if (rect[1] > y) return 0;
    return rect[3] >= y;
}
