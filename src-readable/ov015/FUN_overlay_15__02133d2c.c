// FUN_overlay_15__02133d2c - readable. matched: src/ov015/FUN_overlay_15__02133d2c.c
/* Log optional transition messages and store the new WM manager state. */
#define OV_SELF_02133D2C
#include "psz_ov015_b.h"

void WifiPlayB_WmSetState(int next_state) {
    if (g_WifiPlayB_WmMgrCtx.log)
        g_WifiPlayB_WmMgrCtx.log(0x08000000, OV_CVPTR(g_WifiPlayB_WmLogStateFrom), g_WifiPlayB_WmStateNames[*OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64))]);
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64)) = next_state;
    if (g_WifiPlayB_WmMgrCtx.log)
        g_WifiPlayB_WmMgrCtx.log(0x08000000, OV_CVPTR(g_WifiPlayB_WmLogStateTo), g_WifiPlayB_WmStateNames[*OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64))]);
}
