// FUN_overlay_15__021321bc - readable. matched: src/ov015/FUN_overlay_15__021321bc.c
/* Set per-track volume mask on the shared WFC utility sound handle. */
#define OV_SELF_021321BC
#include "psz_ov015_b.h"

void WifiPlayB_SetSfxTrackVolume(unsigned a, unsigned b) {
    NNS_SndPlayerSetTrackVolume(g_WifiPlayB_SndCtx+148, a, b);
}
