// FUN_overlay_15__021205a8 - readable. matched: src/ov015/FUN_overlay_15__021205a8.c
/* Split and interleave alternating bytes into two halves of a buffer. */
#define OV_SELF_021205A8
#include "psz_ov015_a.h"

void WifiPlayA_AossInterleaveHalves(const signed char *source, unsigned char *out, int size) {
    int i;
    int half = size / 2;
    for (i = 0; i < half; i++)
        out[half + i] ^= source[i];
}
