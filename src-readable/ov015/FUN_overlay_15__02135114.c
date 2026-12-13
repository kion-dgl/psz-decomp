// FUN_overlay_15__02135114 - readable. matched: src/ov015/FUN_overlay_15__02135114.c
/* Power off WM when idle and return transfer session to state 1. */
#define OV_SELF_02135114
#include "psz_ov015_b.h"

int WifiPlayB_SessionFinishShutdown(void) {
    if(WifiPlayB_WmGetState()==1) {
        WifiPlayB_WmPowerOffAsync();
        (g_WifiPlayB_SessionCtx)[2704]=1;
        return 1;
    }
    return 0;
}
