// FUN_overlay_15__02134a78 - readable. matched: src/ov015/FUN_overlay_15__02134a78.c
/* Start wireless transfer session from idle or terminal retry states. */
#define OV_SELF_02134A78
#include "psz_ov015_b.h"

int WifiPlayB_SessionStart(void) {
    unsigned int state=(g_WifiPlayB_SessionCtx)[0xa90];
    if(state==1 || state==26 || state==29) {
        WifiPlayB_SessionPrepareParams();
        WifiPlayB_WmResetAndInit();
        (g_WifiPlayB_SessionCtx)[0xa90]=2;
        return 1;
    }
    return 0;
}
