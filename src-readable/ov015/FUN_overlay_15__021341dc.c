// FUN_overlay_15__021341dc - readable. matched: src/ov015/FUN_overlay_15__021341dc.c
/* Transition to busy and invoke WM_EndMP with mode-1 completion callback. */
#define OV_SELF_021341DC
#include "psz_ov015_b.h"

int WifiPlayB_WmEndMpMode1(void) {
    int status;
    WifiPlayB_WmSetState(3);
    status=WM_EndMP(OV015B_SYM_VPTR(g_WifiPlayB_WmEndMp1ThumbAddr));
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
