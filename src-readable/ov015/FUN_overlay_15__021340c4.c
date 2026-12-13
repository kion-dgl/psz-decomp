// FUN_overlay_15__021340c4 - readable. matched: src/ov015/FUN_overlay_15__021340c4.c
/* Enter data-sharing state and invoke WM_StartKeySharing asynchronously. */
#define OV_SELF_021340C4
#include "psz_ov015_b.h"

int WifiPlayB_WmStartDataSharing(void) {
    int status;
    WifiPlayB_WmSetState(6);
    status=WM_StartKeySharing(OV_CPTR(g_WifiPlayB_WmMgrCtx[1])+ 7680, 13);
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
