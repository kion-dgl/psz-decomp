// FUN_overlay_15__02133054 - readable. matched: src/ov015/FUN_overlay_15__02133054.c
/* Darken main screen brightness to -12 then switch to popup slide-up task. */
#define OV_SELF_02133054
#include "psz_ov015_b.h"

void WifiPlayB_PopupDimInTask(void *task, unsigned unused_data) {
    (g_WifiPlayB_DialogCtx)[26]--;
    G2x_ChangeBlendBrightness_(OV015B_MAIN_BLDCNT_VPTR, (g_WifiPlayB_DialogCtx)[26]);
    if((g_WifiPlayB_DialogCtx)[26]<=-12)WifiPlayB_SetTaskCallback(task, OV015B_SYM_VPTR(WifiPlayB_PopupSlideUpTask));
}
