// FUN_overlay_15__021342a8 - readable. matched: src/ov015/FUN_overlay_15__021342a8.c
/* Transition WM manager to stopped or fatal state from WM_PowerOff callback. */
#define OV_SELF_021342A8
#include "psz_ov015_b.h"

void WifiPlayB_WmPowerOffCallback(const unsigned short *p) {
    if(p[1])WifiPlayB_WmSetState(10);
    else WifiPlayB_WmSetState(0);
}
