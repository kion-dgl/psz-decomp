// FUN_overlay_15__02134d68 - readable. matched: src/ov015/FUN_overlay_15__02134d68.c
/* Read current transfer session state byte and report whether it changed. */
#define OV_SELF_02134D68
#include "psz_ov015_b.h"

void WifiPlayB_SessionPollState(unsigned char *value, unsigned char *changed) {
    *value = g_WifiPlayB_SessionCtx[0xa90];
    *changed = g_WifiPlayB_SessionCtx[0xa90] != g_WifiPlayB_SessionCtx[0xa91];
    g_WifiPlayB_SessionCtx[0xa91] = g_WifiPlayB_SessionCtx[0xa90];
}
