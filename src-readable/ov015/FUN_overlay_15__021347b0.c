// FUN_overlay_15__021347b0 - readable. matched: src/ov015/FUN_overlay_15__021347b0.c
/* Request WM_Disable and transition to fatal state if the call fails. */
#define OV_SELF_021347B0
#include "psz_ov015_b.h"

void WifiPlayB_WmDisableOrFatal(void) {
    if(!WifiPlayB_WmDisableAsync())WifiPlayB_WmSetState(10);
}
