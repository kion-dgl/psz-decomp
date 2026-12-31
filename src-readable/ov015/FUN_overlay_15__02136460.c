// FUN_overlay_15__02136460 - readable. matched: src/ov015/FUN_overlay_15__02136460.c
/* Program horizontal and vertical bounds for main/sub GX window 0 or 1. */
#define OV_SELF_02136460
#include "psz_ov015_b.h"

void WifiPlayB_SetGxWindowRect(int engine, int window, const unsigned short *rect)
{
    if (engine == 1) {
        if (window == 0)
            WifiPlayB_02136460_set_wnd(OV015B_REG_SUB_WIN0H_PTR, rect[0], rect[1], rect[2], rect[3]);
        else
            WifiPlayB_02136460_set_wnd(OV015B_REG_SUB_WIN1H_PTR, rect[0], rect[1], rect[2], rect[3]);
    } else {
        if (window == 0)
            WifiPlayB_02136460_set_wnd(OV015B_REG_MAIN_WIN0H_PTR, rect[0], rect[1], rect[2], rect[3]);
        else
            WifiPlayB_02136460_set_wnd(OV015B_REG_MAIN_WIN1H_PTR, rect[0], rect[1], rect[2], rect[3]);
    }
}
