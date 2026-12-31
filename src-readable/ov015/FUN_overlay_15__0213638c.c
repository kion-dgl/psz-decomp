// FUN_overlay_15__0213638c - readable. matched: src/ov015/FUN_overlay_15__0213638c.c
/* Store two 16-bit coordinates into a 2-element halfword array. */
#define OV_SELF_0213638C
#include "psz_ov015_b.h"

void WifiPlayB_PackPoint16(unsigned int a, unsigned int b, unsigned short *out) {
    out[0]=a;
    out[1]=b;
}
