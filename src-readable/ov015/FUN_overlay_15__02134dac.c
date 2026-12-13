// FUN_overlay_15__02134dac - readable. matched: src/ov015/FUN_overlay_15__02134dac.c
/* Advance WM channel scan and transition session to multiboot start. */
#define OV_SELF_02134DAC
#include "psz_ov015_b.h"

void WifiPlayB_SessionStepChannelScan(void) {
    switch(WifiPlayB_WmGetState()) {
    case 1:
        WifiPlayB_WmStartChannelSearch();
        break;
    case 7:
        *OV_U16PTR(((g_WifiPlayB_SessionCtx)+1610))=WifiPlayB_WmSelectBestChannel();
        *OV_U32PTR(((g_WifiPlayB_SessionCtx)+2712))=0;
        (g_WifiPlayB_SessionCtx)[2704]=3;
        break;
    case 0:
        *OV_U32PTR(((g_WifiPlayB_SessionCtx)+2712))=0;
        (g_WifiPlayB_SessionCtx)[2704]=3;
        break;
    case 9:
        WifiPlayB_WmDisableOrFatal();
        break;
    case 3:
        break;
    default:
        OS_Terminate();
        break;
    }
}
