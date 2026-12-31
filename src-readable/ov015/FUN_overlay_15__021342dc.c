// FUN_overlay_15__021342dc - readable. matched: src/ov015/FUN_overlay_15__021342dc.c
/* Return the current WM manager state word. */
#define OV_SELF_021342DC
#include "psz_ov015_b.h"

unsigned int WifiPlayB_WmGetState(void) {
    unsigned int *context=g_WifiPlayB_WmMgrCtx[1];
    return context[16];
}
