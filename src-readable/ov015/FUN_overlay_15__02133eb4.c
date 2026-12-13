// FUN_overlay_15__02133eb4 - readable. matched: src/ov015/FUN_overlay_15__02133eb4.c
/* Handle WM parent connect, disconnect, and start events with peer filtering. */
#define OV_SELF_02133EB4
#include "psz_ov015_b.h"

void WifiPlayB_WmParentCallback(unsigned short *event) {
    unsigned short aid = event[8];
    unsigned short bit = 1U << aid;
    int status;
    if (event[1]) {
        WifiPlayB_WmRecordError(event[1]);
        WifiPlayB_WmSetState(9);
        return;
    }
    switch (event[4]) {
    case 7:
        if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogChildJoin, aid);
        if (OV015B_WM_FILTER_AT(g_WifiPlayB_WmMgrCtx.state + 76) &&
            !(OV015B_WM_FILTER_AT(g_WifiPlayB_WmMgrCtx.state + 76))(event)) {
            status = WM_Disconnect(0, event[8]);
            if (status != 2) {
                WifiPlayB_WmRecordError(status);
                WifiPlayB_WmSetState(9);
            }
            return;
        }
        *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 82)) |= bit;
        break;
    case 9:
        if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogChildLeave, aid);
        *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 82)) &= ~bit;
        break;
    case 0:
        if (!WifiPlayB_WmStartMp()) WifiPlayB_WmSetState(9);
        break;
    case 2: break;
    default:
        if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogUnknownEvt, event[4]);
        break;
    }
}
