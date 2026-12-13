// FUN_overlay_15__02133430 - readable. matched: src/ov015/FUN_overlay_15__02133430.c
/* Slide popup dialog off the bottom of the screen then undim or destroy. */
#define OV_SELF_02133430
#include "psz_ov015_b.h"

void WifiPlayB_PopupSlideDownTask(void *task) {
    int x, y;
    WifiPlayB_GetSpriteOamPos(**OV015B_VPPPTR(g_WifiPlayB_DialogCtx), 0, &x, &y);
    y+=12;
    WifiPlayB_LayoutPopupAtY(y);
    if(y>=192) {
        if((*OV015B_U8PPTR(g_WifiPlayB_DialogCtx))[30])WifiPlayB_SetTaskCallback(task, OV_VPTR(WifiPlayB_PopupDimOutTask));
        else WifiPlayB_SetTaskCallback(task, OV_VPTR(g_WifiPlayB_PopupCleanupThumbAddr));
    }
}
