// FUN_overlay_15__02136bc8 - readable. matched: src/ov015/FUN_overlay_15__02136bc8.c
/* Write current or previous stylus coordinates and return active touch flag. */
#define OV_SELF_02136BC8
#include "psz_ov015_b.h"

int WifiPlayB_GetTouchPos(unsigned short *out) {
    WifiPlayB_02136BC8_TouchData *p;
    if ((OV015B_EXTKEYIN_U16 & 0x8000) >> 15)
        return 0;
    p = g_WifiPlayB_InputMgr[1];
    if (!p->flag) {
        out[0] = p->w[22];
        out[1] = p->w[23];
        return 0;
    }
    out[0] = p->w[20];
    out[1] = p->w[21];
    return 1;
}
