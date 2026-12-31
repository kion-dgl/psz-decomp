// FUN_overlay_15__021340f0 - readable. matched: src/ov015/FUN_overlay_15__021340f0.c
/* Invoke WM_EndDataSharing asynchronously and record any immediate error. */
#define OV_SELF_021340F0
#include "psz_ov015_b.h"

int WifiPlayB_WmEndDataSharingNow(void) {
    int status=WM_EndDataSharing(g_WifiPlayB_WmMgrCtx[1]+7680);
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
