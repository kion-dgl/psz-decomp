// FUN_overlay_15__02136b88 - readable. matched: src/ov015/FUN_overlay_15__02136b88.c
/* Convert [x, y, w, h] box to bounds and test stylus trigger hit. */
#define OV_SELF_02136B88
#include "psz_ov015_b.h"

int WifiPlayB_IsTouchTrigInBox(unsigned short *p) {
    unsigned short bounds[4];
    if ((OV_S32((g_Arm9_ExtKeyInput & 0x8000))) >> 15) return 0;
    bounds[0] = p[0];
    bounds[1] = p[1];
    bounds[2] = p[0] + p[2];
    bounds[3] = p[1] + p[3];
    return WifiPlayB_IsTouchTrigInRect(bounds);
}
