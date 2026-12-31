// FUN_overlay_15__0213448c - readable. matched: src/ov015/FUN_overlay_15__0213448c.c
/* Pick a channel from the quietest-channel bitmask and return to idle state. */
#define OV_SELF_0213448C
#include "psz_ov015_b.h"

int WifiPlayB_WmSelectBestChannel(void) {
    if (*OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64)) != 7)
        OS_Terminate();
    WifiPlayB_WmSetState(1);
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 92)) = WifiPlayB_WmPickRandomChannelBit(*OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 96)));
    if (g_WifiPlayB_WmMgrCtx.log)
        g_WifiPlayB_WmMgrCtx.log(0x08000000, OV_CVPTR(g_WifiPlayB_WmLogChosenChan), *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 92)));
    return *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 92));
}
