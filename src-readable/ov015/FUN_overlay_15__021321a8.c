// FUN_overlay_15__021321a8 - readable. matched: src/ov015/FUN_overlay_15__021321a8.c
/* Set playback volume on the shared WFC utility sound handle. */
#define OV_SELF_021321A8
#include "psz_ov015_b.h"

void WifiPlayB_SetSfxVolume(unsigned int value) {
    SndHandle_SetVolume(g_WifiPlayB_SndCtx+ 148, value);
}
