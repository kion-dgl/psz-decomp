// FUN_overlay_15__021363a4 - readable. matched: src/ov015/FUN_overlay_15__021363a4.c
/* Build an [x0, y0, x1, y1] halfword rectangle from origin and size pairs. */
#define OV_SELF_021363A4
#include "psz_ov015_b.h"

void WifiPlayB_MakeRectFromOriginSize(const unsigned short *a, const unsigned short *b, unsigned short *out) {
    out[0]=a[0];
    out[1]=a[1];
    out[2]=a[0]+b[0];
    out[3]=a[1]+b[1];
}
