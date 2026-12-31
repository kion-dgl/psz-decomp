// FUN_overlay_15__0212c708 - readable. matched: src/ov015/FUN_overlay_15__0212c708.c
/* Validate all four IP octets/subnet mask and commit to config. */
#define OV_SELF_0212C708
#define OV015A_V_G_WIFIPLAYA_IPINPUTLIMITS_2
#include "psz_ov015_a.h"

int WifiPlayA_IpInputValidateSave(void)
{
    WifiPlayA_Str4_0212C708 limit = g_WifiPlayA_IpInputLimits;
    int mode;
    unsigned char address[4];
    unsigned char *p;
    int group, digit, seenZero, bit;
    for (group = 0; group < 4; group++) {
        p = g_WifiPlayA_IpInputState + 8 + group * 3;
        if (p[0] == ' ') continue;
        for (digit = 0; digit < 3; digit++) {
            if (p[digit] > limit.b[digit]) return 0;
            if (p[digit] < limit.b[digit]) break;
        }
    }
    WifiPlayB_FormatHexText(g_WifiPlayA_IpInputState + 8, address);
    WifiPlayA_SceneGetSubModes(&mode, 0);
    if (mode == 1) {
        seenZero = 0;
        for (group = 0; group < 4; group++) {
            for (bit = 0; bit < 8; bit++) {
                if (seenZero) { /* note: dangling-else guard */
                    if (address[group] & (1 << (7 - bit))) return 0;
                } else
                    if (!(address[group] & (1 << (7 - bit)))) seenZero = 1;
            }
        }
        return 1;
    }
    if (DwcNet_IsValidUnicastOctet(address)) return 1;
    return 0;
}
