// FUN_overlay_15__02132190 - readable. matched: src/ov015/FUN_overlay_15__02132190.c
/* Start sound sequence ID on the shared WFC utility sound handle. */
#define OV_SELF_02132190
#include "psz_ov015_b.h"

int WifiPlayB_PlaySfx(unsigned value) {
    return SndArcPlayer_StartSeqEx(g_WifiPlayB_SndCtx+148, 0, value);
}
