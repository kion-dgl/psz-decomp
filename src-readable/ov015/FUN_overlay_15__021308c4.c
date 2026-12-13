// FUN_overlay_15__021308c4 - readable. matched: src/ov015/FUN_overlay_15__021308c4.c
/* Advance the error-notice frame counter and transition after 120 frames. */
#define OV_SELF_021308C4
#include "psz_ov015_b.h"

void WifiPlayB_TickErrorNoticeTimer(void) {
    unsigned char *p=g_WifiPlayB_ErrorNoticeTimer;
    ++*p;
    if(*p>=120)WifiPlayB_SetNextSceneProc(OV_VPTR(g_WifiPlayB_ErrorExitThumbAddr));
}
