// FUN_overlay_15__02133e08 - readable. matched: src/ov015/FUN_overlay_15__02133e08.c
/* Generate WEP key via callback and invoke WM_SetWEPKey asynchronously. */
#define OV_SELF_02133E08
#include "psz_ov015_b.h"

int WifiPlayB_WmStartSetWepKey(void) {
    int status;
    WifiPlayB_WmSetState(3);
    status = (*(int (**)(void *, void *))(g_WifiPlayB_WmMgrCtx.state + 5036))(g_WifiPlayB_WmMgrCtx.state + 5056, g_WifiPlayB_WmMgrCtx.state);
    status = WM_SetWEPKey(WifiPlayB_WmSetWepKeyCallback, status, g_WifiPlayB_WmMgrCtx.state + 5056);
    if (status != 2) {
        WifiPlayB_WmRecordError(status);
        WifiPlayB_WmSetState(9);
        return 0;
    }
    return 1;
}
