// FUN_overlay_15__02134878 - readable. matched: src/ov015/FUN_overlay_15__02134878.c
/* Assert idle WM state and call WM_PowerOff asynchronously. */
#define OV_SELF_02134878
#include "psz_ov015_b.h"

int WifiPlayB_WmPowerOffAsync(void) {
    if(g_WifiPlayB_WmMgrCtx[1][16]!=1)OS_Terminate();
    WifiPlayB_WmSetState(3);
    if(WM_PowerOff(OV015B_SYM_VPTR(WifiPlayB_WmPowerOffCallback))!=2) {
        WifiPlayB_WmSetState(9);
        return 0;
    }
    return 1;
}
