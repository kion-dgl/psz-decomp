// FUN_overlay_15__02133004 - readable. matched: src/ov015/FUN_overlay_15__02133004.c
/* Remove active popup input task and schedule the slide-down close task. */
#define OV_SELF_02133004
#include "psz_ov015_b.h"

void WifiPlayB_ClosePopupDialog(void) {
    void ***g=g_WifiPlayB_DialogCtx;
    void *task;
    WifiPlayB_QueueTaskRemoval(0, (*g)[5]);
    task=WifiPlayB_SpawnTask(1, OV015B_SYM_VPTR(g_WifiPlayB_PopupCloseThumbAddr), 0, 120);
    (*g)[5]=task;
}
