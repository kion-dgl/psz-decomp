// FUN_overlay_15__02134634 - readable. matched: src/ov015/FUN_overlay_15__02134634.c
/* Populate parent parameters (TGID, channel, beacon period) and apply them. */
#define OV_SELF_02134634
#include "psz_ov015_b.h"
#pragma opt_dead_assignments off
#pragma opt_propagation off

int WifiPlayB_WmConfigureParent(int mode, unsigned short id, unsigned short value) {
    int dummy = (*OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64)) == 1) || (OS_Terminate(), 0);
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 4772)) = 384;
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 4768)) = 224;
    if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogParentRecvSize, *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 4772)));
    if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogParentSendSize, *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 4768)));
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 68)) = mode;
    WifiPlayB_WmSetState(3);
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 12)) = id;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 50)) = value;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 24)) = WM_GetDispersionBeaconPeriod();
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 52)) = 208;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 54)) = 68;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 16)) = 2;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 22)) = 0;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 18)) = 0;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 14)) = 1;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 20)) = mode == 2;
    if (mode == 0 || mode == 2 || mode == 4) return WifiPlayB_WmStartSetParentParam();
    if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogBadMode, mode);
    return 0;
}
