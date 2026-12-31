// FUN_overlay_15__02134288 - readable. matched: src/ov015/FUN_overlay_15__02134288.c
/* Transition WM manager to idle or error state from WM_Disable callback. */
#define OV_SELF_02134288
#include "psz_ov015_b.h"

void WifiPlayB_WmDisableCallback(unsigned short *p) {
    if(p[1]) {
        WifiPlayB_WmSetState(9);
        WifiPlayB_WmRecordError(p[1]);
    } else WifiPlayB_WmSetState(1);
}
