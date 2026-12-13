// FUN_overlay_15__02134740 - readable. matched: src/ov015/FUN_overlay_15__02134740.c
/* Step WM_StepDataSharing, logging busy/error codes and returning success. */
#define OV_SELF_02134740
#include "psz_ov015_b.h"

int WifiPlayB_WmStepDataSharing(void *input_arg) {
    int status = WM_StepDataSharing(g_WifiPlayB_WmMgrCtx.state + 5088, input_arg, g_WifiPlayB_WmMgrCtx.state + 7168);
    if (status == 7) {
        if (g_WifiPlayB_WmMgrCtx.log)
            g_WifiPlayB_WmMgrCtx.log(0x08000000, OV_CVPTR(g_WifiPlayB_WmLogDsBusy));
        return 0;
    } else if (status == 5) {
        if (g_WifiPlayB_WmMgrCtx.log)
            g_WifiPlayB_WmMgrCtx.log(0x08000000, OV_CVPTR(g_WifiPlayB_WmLogDsFailed));
        WifiPlayB_WmRecordError(status);
        return 0;
    } else if (status) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
