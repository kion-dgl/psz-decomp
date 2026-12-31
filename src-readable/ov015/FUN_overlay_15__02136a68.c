// FUN_overlay_15__02136a68 - readable. matched: src/ov015/FUN_overlay_15__02136a68.c
/* Return 1 if stylus was newly pressed inside rect while lid is open. */
#define OV_SELF_02136A68
#include "psz_ov015_b.h"

int WifiPlayB_IsTouchTrigInRect(const unsigned short *rect) {
    struct WifiPlayB_02136A68_Input *input;
    unsigned int x, y;
    if (((*OV015B_REG_EXTKEYIN_PTR) & 0x8000) >> 15) return 0;
    input = g_WifiPlayB_InputMgr.input;
    if (!input->b1) return 0;
    x = input->w[20];
    if (rect[0] > x) return 0;
    if (rect[2] < x) return 0;
    y = input->w[21];
    if (rect[1] > y) return 0;
    return rect[3] >= y;
}
