// FUN_overlay_15__0212c3e8 - readable. matched: src/ov015/FUN_overlay_15__0212c3e8.c
/* Verify the current IP octet string does not exceed the numeric limit. */
#define OV_SELF_0212C3E8
#define OV015A_V_AT1_MI_CPUCOPY8_1
#include "psz_ov015_a.h"

int WifiPlayA_IpInputCheckOctetLimit(int threshold) {
    unsigned char text[4];
    unsigned char *self = g_WifiPlayA_IpInputState;
    unsigned char *field = self + 8 + 3 * self[20];
    int i;
    if (*field && *field != 32) return 1;
    AT1_MI_CpuCopy8(field, text, 3);
    text[3] = 0;
    for (i = 0; i < 3; i++) {
        if (text[i]) break;
        text[i] = 32;
    }
    if (G10_Atoi(OV_PTR(char *, text)) >= threshold) return 1;
    return 0;
}
