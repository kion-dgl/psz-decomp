// FUN_overlay_15__021320a8 - readable. matched: src/ov015/FUN_overlay_15__021320a8.c
/* Parse four 3-character decimal fields into a 4-byte IPv4 address. */
#define OV_SELF_021320A8
#include "psz_ov015_b.h"

void WifiPlayB_ParseIpv4Octets(const char *source, unsigned char *out) {
    unsigned char text[4];
    int i, j;
    AT1_MI_CpuFill8(text, 0, 4);
    for (i = 0; i < 4; i++) {
        AT1_MI_CpuCopy8(source + 3 * i, text, 3);
        for (j = 0; j < 3; j++) {
            if (text[j]) break;
            text[j] = ' ';
        }
        out[i] = G10_Atoi(text);
    }
}
