// FUN_overlay_15__021345c8 - readable. matched: src/ov015/FUN_overlay_15__021345c8.c
/* Transition to busy and call WM_Initialize with the init callback. */
#define OV_SELF_021345C8
#include "psz_ov015_b.h"

int WifiPlayB_WmInitAsync(void) {
    int code;
    WifiPlayB_WmSetState(3);
    code=WM_Initialize(*OV015B_CPPPTR((OV_U32(g_WifiPlayB_WmMgrCtx) + 4u))+ 128, WifiPlayB_WmInitCallback, 2);
    if(code!=2) {
        WifiPlayB_WmRecordError(code);
        WifiPlayB_WmSetState(10);
        return 0;
    }
    return 1;
}
