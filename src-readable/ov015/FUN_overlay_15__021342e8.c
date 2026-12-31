// FUN_overlay_15__021342e8 - readable. matched: src/ov015/FUN_overlay_15__021342e8.c
/* Seed channel RNG from MAC and clock, then start measuring channel 1. */
#define OV_SELF_021342E8
#include "psz_ov015_b.h"

int WifiPlayB_WmStartChannelSearch(void) {
    unsigned short mac[3];
    unsigned int status;
    OS_GetMacAddress(mac);
    { unsigned int seed = OV015B_REG_VBLANK_TICK; *OV_U32PTR((g_WifiPlayB_WmMgrCtx.state + 88)) = mac[2] + (mac[1] + (mac[0] + seed)); }
    *OV_U32PTR((g_WifiPlayB_WmMgrCtx.state + 88)) =
        *OV_U32PTR((g_WifiPlayB_WmMgrCtx.state + 88)) * 0x10dcdU + 12345U;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 92)) = 0;
    *OV_U16PTR((g_WifiPlayB_WmMgrCtx.state + 94)) = 101;
    WifiPlayB_WmSetState(3);
    status = WifiPlayB_WmMeasureNextChannel(1);
    if (status == 24) {
        WifiPlayB_WmRecordError(24);
        WifiPlayB_WmSetState(9);
        return 0;
    }
    if (status != 2) {
        WifiPlayB_WmRecordError(status);
        WifiPlayB_WmSetState(9);
        return 0;
    }
    return 1;
}
