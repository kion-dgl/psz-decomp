// FUN_overlay_15__021344dc - readable. matched: src/ov015/FUN_overlay_15__021344dc.c
/* Select a 1-based channel index uniformly at random from a 16-bit bitmask. */
#define OV_SELF_021344DC
#include "psz_ov015_b.h"

short WifiPlayB_WmPickRandomChannelBit(unsigned short mask) {
    short i;
    short last = 0;
    unsigned short count = 0;
    unsigned short n;
    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1)
        return last;
    g_WifiPlayB_WmMgrCtx.rng->seed = g_WifiPlayB_WmMgrCtx.rng->seed * 0x10dcd + 12345;
    n = OV_U16(((count * (g_WifiPlayB_WmMgrCtx.rng->seed & 0xff)) >> 8));
    for (i = 0; i < 16; i++) {
        if (mask & 1) {
            if (n == 0)
                return i + 1;
            n--;
        }
        mask >>= 1;
    }
    return 0;
}
