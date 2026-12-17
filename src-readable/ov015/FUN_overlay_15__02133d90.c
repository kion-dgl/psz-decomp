// FUN_overlay_15__02133d90 - readable. matched: src/ov015/FUN_overlay_15__02133d90.c
/* Invoke WM_SetParentParameter asynchronously and record error on failure. */
#define OV_SELF_02133D90
#include "psz_ov015_b.h"

int WifiPlayB_WmStartSetParentParam(void) {
    int status;
    WifiPlayB_WmSetState(3);
    status=WM_SetParentParameter(OV_U32(g_WifiPlayB_WmParentParamThumbAddr), g_WifiPlayB_WmMgrCtx[1]);
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        WifiPlayB_WmSetState(9);
        return 0;
    }
    return 1;
}
