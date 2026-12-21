// FUN_overlay_15__0212c6c0 - readable. matched: src/ov015/FUN_overlay_15__0212c6c0.c
/* Strip leading zeros from each IP octet field before saving. */
#define OV_SELF_0212C6C0
#include "psz_ov015_a.h"

void WifiPlayA_IpInputNormalizeZeros(void) {
    unsigned char *p;
    int group;
    int index;
    for (group = 0; group < 4; group++) {
        p = g_WifiPlayA_IpInputState + 8 + group * 3;
        for (index = 0; index < 3; index++) {
            if (p[index] != '0' && p[index] != ' ' && p[index]) break;
            p[index] = (index == 2) ? '0' : ' ';
        }
    }
    WifiPlayA_IpInputDrawOctets();
}
