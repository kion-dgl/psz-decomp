// FUN_overlay_15__02134114 - readable. matched: src/ov015/FUN_overlay_15__02134114.c
/* Transition to busy and invoke WM_EndMP with mode-0 completion callback. */
#define OV_SELF_02134114
#include "psz_ov015_b.h"

int WifiPlayB_WmEndMpMode0(void) {
    int status;
    WifiPlayB_WmSetState(3);
    status=WM_EndMP(OV015B_SYM_VPTR(g_WifiPlayB_WmEndMp0ThumbAddr));
    if(status!=2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
