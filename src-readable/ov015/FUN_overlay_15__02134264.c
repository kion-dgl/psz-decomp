// FUN_overlay_15__02134264 - readable. matched: src/ov015/FUN_overlay_15__02134264.c
/* Transition to busy and invoke WM_Disable with completion callback. */
#define OV_SELF_02134264
#include "psz_ov015_b.h"

int WifiPlayB_WmDisableAsync(void) {
    int status;
    WifiPlayB_WmSetState(3);
    status=WM_Disable(OV015B_SYM_VPTR(WifiPlayB_WmDisableCallback));
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
