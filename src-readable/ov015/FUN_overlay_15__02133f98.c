// FUN_overlay_15__02133f98 - readable. matched: src/ov015/FUN_overlay_15__02133f98.c
/* Configure send/recv buffers and invoke WM_StartMP asynchronously. */
#define OV_SELF_02133F98
#include "psz_ov015_b.h"

int WifiPlayB_WmStartMp(void) {
    char *state;
    int status;
    if (*OV_U32PTR((g_WifiPlayB_WmMgrCtx.state + 64)) - 4 <= 2) return 1;
    WifiPlayB_WmSetState(4);
    state = g_WifiPlayB_WmMgrCtx.state;
    status = WM_StartMP(WifiPlayB_WmStartMpCallback, state + 4192,
        OV_U16(*OV_S32PTR((state + 4772))), state + 3968,
        OV_U16(*OV_S32PTR((state + 4768))), 1);
    if (status != 2) {
        WifiPlayB_WmRecordError(status);
        return 0;
    }
    return 1;
}
