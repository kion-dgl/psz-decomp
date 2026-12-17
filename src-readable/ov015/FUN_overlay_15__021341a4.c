// FUN_overlay_15__021341a4 - readable. matched: src/ov015/FUN_overlay_15__021341a4.c
/* If in data-sharing state, transition to busy and invoke WM_EndDataSharing. */
#define OV_SELF_021341A4
#include "psz_ov015_b.h"

int WifiPlayB_WmStopDataSharing(void) {
    int code;
    char *state=g_WifiPlayB_WmMgrCtx.field_4;
    if(*OV_S32PTR((state+ 64))!=6)return 0;
    WifiPlayB_WmSetState(3);
    code=WM_EndDataSharing(g_WifiPlayB_WmMgrCtx.field_4+ 7680);
    if(code!=2) {
        WifiPlayB_WmRecordError(code);
        return 0;
    }
    return 1;
}
