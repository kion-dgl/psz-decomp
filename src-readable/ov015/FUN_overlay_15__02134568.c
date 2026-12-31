// FUN_overlay_15__02134568 - readable. matched: src/ov015/FUN_overlay_15__02134568.c
/* Zero WM session state fields and call asynchronous WM_Initialize. */
#define OV_SELF_02134568
#include "psz_ov015_b.h"

int WifiPlayB_WmResetAndInit(void) {
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.ptr + 4772)) = 0;
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.ptr + 4768)) = 0;
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.ptr + 72)) = 0;
    *OV_S16PTR((g_WifiPlayB_WmMgrCtx.ptr + 80)) = 0;
    *OV_S16PTR((g_WifiPlayB_WmMgrCtx.ptr + 82)) = 1;
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.ptr + 84)) = 0;
    *OV_S32PTR(g_WifiPlayB_WmMgrCtx.ptr) = 0;
    *OV_S16PTR((g_WifiPlayB_WmMgrCtx.ptr + 4)) = 0;
    *OV_S32PTR((g_WifiPlayB_WmMgrCtx.ptr + 76)) = 0;
    switch (WifiPlayB_WmInitAsync()) { case 0: return 0; default: return 1; }
}
