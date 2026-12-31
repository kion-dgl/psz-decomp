// FUN_overlay_15__021313d0 - readable. matched: src/ov015/FUN_overlay_15__021313d0.c
/* Center the scrollbar thumb at the touched Y coordinate within track bounds. */
#define OV_SELF_021313D0
#include "psz_ov015_b.h"

void WifiPlayB_JumpScrollBarToTouch(void) {
    unsigned short point[2];
    unsigned char *p;
    unsigned int span;
    int y;
    WifiPlayB_GetTouchPos(point);
    p = g_WifiPlayB_ScrollBar;
    span = g_WifiPlayB_ScrollThumbHeights.a[p[27]];
    y = OV_S32(point[1]) - *OV_U16PTR((p + 18)) - (span >> 1);
    if (y < 0) y = 0;
    else if (y >= OV_S32((p[25] - span))) y = p[25] - span;
    WifiPlayB_MoveScrollThumb(y);
    g_WifiPlayB_ScrollBar[29] = 3;
}
