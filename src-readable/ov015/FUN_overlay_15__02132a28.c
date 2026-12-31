// FUN_overlay_15__02132a28 - readable. matched: src/ov015/FUN_overlay_15__02132a28.c
/* Start WM_StartScanEx with the configured scan parameter block. */
#define OV_SELF_02132A28
#include "psz_ov015_b.h"

int WifiPlayB_BeginWmScanEx(void) {
    return WM_StartScanEx(OV015B_SYM_VPTR(g_WifiPlayB_ApScanCbThumbAddr), g_WifiPlayB_ApScanCtx+4980)==2;
}
