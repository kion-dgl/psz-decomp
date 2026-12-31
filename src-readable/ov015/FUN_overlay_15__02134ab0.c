// FUN_overlay_15__02134ab0 - readable. matched: src/ov015/FUN_overlay_15__02134ab0.c
/* Advance transfer session from ready (5) to downloading (6) state. */
#define OV_SELF_02134AB0
#include "psz_ov015_b.h"

int WifiPlayB_SessionStartDownload(void) {
    unsigned char *p=g_WifiPlayB_SessionCtx;
    if(p[2704]==5) {
        p[2704]=6;
        WifiPlayB_MbBeginAllDownloads();
        return 1;
    }
    return 0;
}
