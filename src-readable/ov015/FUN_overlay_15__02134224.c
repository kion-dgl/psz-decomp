// FUN_overlay_15__02134224 - readable. matched: src/ov015/FUN_overlay_15__02134224.c
/* Invoke WM_Disconnect for child 0, falling back to disable on error. */
#define OV_SELF_02134224
#include "psz_ov015_b.h"

int WifiPlayB_WmDisconnectChild(void) {
    int status;
    WifiPlayB_WmSetState(3);
    status=WM_Disconnect(OV015B_SYM_VPTR(g_WifiPlayB_WmDisconnectThumbAddr), 0);
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        WifiPlayB_WmDisableOrFatal();
        return 0;
    }
    return 1;
}
