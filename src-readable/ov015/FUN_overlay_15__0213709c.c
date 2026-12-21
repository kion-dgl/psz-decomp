// FUN_overlay_15__0213709c - readable. matched: src/ov015/FUN_overlay_15__0213709c.c
/* Zero-extend up to max-1 ASCII bytes into a NUL-terminated UTF-16 buffer. */
#define OV_SELF_0213709C
#include "psz_ov015_b.h"

int WifiPlayB_AsciiToUtf16(unsigned short *out, const unsigned char *in, int max) {
    int limit = max - 1;
    int count;
    for (count = 0; count < limit; count++) {
        unsigned char c = in[count];
        if (c == 0)
            break;
        out[count] = c;
    }
    out[count] = 0;
    return count;
}
