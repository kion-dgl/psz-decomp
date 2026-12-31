// FUN_overlay_15__02120808 - readable. matched: src/ov015/FUN_overlay_15__02120808.c
/* Seed from the RTC on first call and return a 16-bit PRNG value. */
#define OV_SELF_02120808
#define OV015A_V_G_WIFIPLAYA_AOSSCONTEXT_1
#include "psz_ov015_a.h"

int WifiPlayA_AossNextRandom(void) {
    if (g_WifiPlayA_AossContext[2] == 0) {
        int rtc[3];
        unsigned int seed = 0;

        WifiPlayA_MemSet(rtc, 0, 12);
        if (RTC_GetTime(rtc) == 0) {
            seed += rtc[0] << 10;
            seed += rtc[1] << 3;
            seed += rtc[2];
        }
        g_WifiPlayA_AossContext[6] = seed;
        g_WifiPlayA_AossContext[7] = 0x5d588b65u;
        g_WifiPlayA_AossContext[8] = 0x00269ec3u;
        g_WifiPlayA_AossContext[2] = 1;
    }
    g_WifiPlayA_AossContext[6] = g_WifiPlayA_AossContext[7] * g_WifiPlayA_AossContext[6] + g_WifiPlayA_AossContext[8];
    return (unsigned short)(((g_WifiPlayA_AossContext[6] >> 16) * 0x7fff) >> 16);
}
