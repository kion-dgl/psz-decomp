// FUN_overlay_15__021204c0 - readable. matched: src/ov015/FUN_overlay_15__021204c0.c
/* Generate the 256-entry IEEE CRC-32 lookup table. */
#define OV_SELF_021204C0
#include "psz_ov015_a.h"

void WifiPlayA_InitCrc32Table(void *unused, unsigned int *out) {
    unsigned int c;
    int n, k;
    for (n = 0; n < 256; n++) {
        c = (unsigned int)n;
        for (k = 0; k < 8; k++) {
            if (c & 1) c = 0xedb88320U ^ (c >> 1);
            else c = c >> 1;
        }
        *out++ = c;
    }
}
