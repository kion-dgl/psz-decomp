// FUN_overlay_15__021347c4 - readable. matched: src/ov015/FUN_overlay_15__021347c4.c
/* Dispatch the appropriate MP/data-sharing/disable teardown for current state. */
#define OV_SELF_021347C4
#include "psz_ov015_b.h"

void WifiPlayB_WmShutdownSession(void) {
    int state = *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64));
    if (state == 1) {
        if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogAlreadyIdle);
        return;
    }
    if (g_WifiPlayB_WmMgrCtx.log) g_WifiPlayB_WmMgrCtx.log(0x08000000, g_WifiPlayB_WmLogShutdownState, state);
    state = *OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 64));
    if (state != 6 && state != 5 && state != 4) {
        WifiPlayB_WmSetState(3);
        WifiPlayB_WmDisableOrFatal();
        return;
    }
    WifiPlayB_WmSetState(3);
    switch (*OV_S32PTR((g_WifiPlayB_WmMgrCtx.state + 68))) {
    case 3: if (!WifiPlayB_WmStopDataSharing()) WifiPlayB_WmDisableOrFatal(); break;
    case 1: case 5: if (!WifiPlayB_WmEndMpMode1()) WifiPlayB_WmDisableOrFatal(); break;
    case 2: if (!WifiPlayB_WmEndDataSharingNow()) WifiPlayB_WmDisableOrFatal(); break;
    case 0: case 4: if (!WifiPlayB_WmEndMpMode0()) WifiPlayB_WmDisableOrFatal(); break;
    }
}
