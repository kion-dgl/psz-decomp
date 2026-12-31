// FUN_overlay_15__0212088c - readable. matched: src/ov015/FUN_overlay_15__0212088c.c
/* Extract BSSID, SSID, channel, and security mode from a beacon. */
#define OV_SELF_0212088C
#include "psz_ov015_a.h"

void WifiPlayA_WcmParseBeacon(const unsigned char *source, unsigned char *out) {
    int i, count, mode;
    *OV_PTR(unsigned int *, out) = OV015A_CU16_AT(source, 10);
    AT1_MI_CpuCopy16(source + 12, out + 4, 32);
    OV_U32_AT(out, 36) = OV015A_CU16_AT(source, 54);
    AT1_MI_CpuCopy16(source + 4, out + 48, 6);
    count = 0;
    for (i = 0; i < 12; i++) {
        if (OV015A_CU16_AT(source, 48) & g_WifiPlayA_WcmSecurityFlags[i].mask) {
            out[60 + count] = g_WifiPlayA_WcmSecurityFlags[i].value;
            if (OV015A_CU16_AT(source, 46) & g_WifiPlayA_WcmSecurityFlags[i].mask)
                out[60 + count] |= 128;
            count++;
        }
    }
    OV_S32_AT(out, 56) = count;
    OV_U32_AT(out, 76) = OV015A_CU16_AT(source, 50);
    mode = OV015A_CU16_AT(source, 44) & 3;
    if (mode == 1) OV_S32_AT(out, 80) = 1;
    else if (mode == 2) OV_S32_AT(out, 80) = 2;
    else OV_S32_AT(out, 80) = 0;
}
