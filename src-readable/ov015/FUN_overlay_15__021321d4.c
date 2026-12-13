// FUN_overlay_15__021321d4 - readable. matched: src/ov015/FUN_overlay_15__021321d4.c
/* Stop active playback on the shared WFC utility sound handle. */
#define OV_SELF_021321D4
#include "psz_ov015_b.h"

void WifiPlayB_StopSfx(void){SndHandle_Stop(g_WifiPlayB_SndCtx+148,0);}
