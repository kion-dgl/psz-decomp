// FUN_overlay_15__02134170 - readable. matched: src/ov015/FUN_overlay_15__02134170.c
/* Invoke WM_EndParent asynchronously and record any immediate error. */
#define OV_SELF_02134170
#include "psz_ov015_b.h"

int WifiPlayB_WmEndParentNow(void) {
    int status;
    status=WM_EndParent(OV015B_SYM_VPTR(g_WifiPlayB_WmEndParentThumbAddr));
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
