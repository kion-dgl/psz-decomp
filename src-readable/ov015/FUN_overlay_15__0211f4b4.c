// FUN_overlay_15__0211f4b4 - readable. matched: src/ov015/FUN_overlay_15__0211f4b4.c
/* Populate the default AOSS discovery SSID entry and length. */
#define OV_SELF_0211F4B4
#define OV015A_V_G_WIFIPLAYA_AOSSDEFAULTSSID_1
#define OV015A_V_G_WIFIPLAYA_AOSSSCRAMBLEKEY_2
#define OV015A_V_WIFIPLAYA_MEMCPY_3
#define OV015A_V_WIFIPLAYA_STRLEN_2
#include "psz_ov015_a.h"

int WifiPlayA_AossBuildDefaultSsid(unsigned int *p) {
    p[0] = WifiPlayA_StrLen(g_WifiPlayA_AossDefaultSsid);
    WifiPlayA_MemCpy(p + 1, g_WifiPlayA_AossDefaultSsid, p[0]);
    p[9] = 1;
    p[10] = WifiPlayA_StrLen(g_WifiPlayA_AossScrambleKey);
    if (p[10] > 13) return -1;
    WifiPlayA_MemCpy(p + 11, g_WifiPlayA_AossScrambleKey, p[10]);
    return 0;
}
