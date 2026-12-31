// FUN_overlay_15__02133484 - readable. matched: src/ov015/FUN_overlay_15__02133484.c
/* Restore main screen brightness back to 0 then hand off to popup cleanup. */
#define OV_SELF_02133484
#include "psz_ov015_b.h"

void WifiPlayB_PopupDimOutTask(void *task, unsigned unused_data) {
    (*OV015B_S8PPTR(g_WifiPlayB_DialogCtx))[26]++;
    G2x_ChangeBlendBrightness_(OV_VPTR(g_WifiPlayB_MainBlendRegSym), (*OV015B_S8PPTR(g_WifiPlayB_DialogCtx))[26]);
    if((*OV015B_S8PPTR(g_WifiPlayB_DialogCtx))[26]>=0)WifiPlayB_SetTaskCallback(task, OV_VPTR(g_WifiPlayB_PopupCleanupThumbAddr));
}
