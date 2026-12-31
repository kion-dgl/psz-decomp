// FUN_overlay_15__02133094 - readable. matched: src/ov015/FUN_overlay_15__02133094.c
/* Slide popup dialog upward to target Y then spawn popup input handler. */
#define OV_SELF_02133094
#include "psz_ov015_b.h"

void WifiPlayB_PopupSlideUpTask(void *task) {
    int x, y;
    int target;
    WifiPlayB_GetSpriteOamPos(g_WifiPlayB_DialogCtx->obj_count, 0, &x, &y);
    y -= 12;
    target = g_WifiPlayB_PopupTargetY[g_WifiPlayB_DialogCtx->font_ptr][0];
    if (y > target) {
        WifiPlayB_LayoutPopupAtY(y);
        return;
    }
    WifiPlayB_LayoutPopupAtY(target);
    if (g_WifiPlayB_DialogCtx->font_ptr == 5)
        g_WifiPlayB_DialogCtx->task_ptr = WifiPlayB_SpawnTask(0, g_WifiPlayB_PopupInputAltThumbAddr, 0, 120);
    else
        g_WifiPlayB_DialogCtx->task_ptr = WifiPlayB_SpawnTask(0, g_WifiPlayB_PopupInputThumbAddr, 0, 120);
    WifiPlayB_QueueTaskRemoval(1, task);
}
