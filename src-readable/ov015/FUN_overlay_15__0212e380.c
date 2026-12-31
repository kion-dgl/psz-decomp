// FUN_overlay_15__0212e380 - readable. matched: src/ov015/FUN_overlay_15__0212e380.c
/* Validate active profile SSID, DNS, and static IP/subnet fields. */
#define OV_SELF_0212E380
#include "psz_ov015_b.h"

int WifiPlayB_ValidateActiveProfile(void)
{
    unsigned char *cfg = WifiPlayB_GetActiveProfile();
    if (cfg[0x40] == 0) return 0;
    if (cfg[0xf6] == 0 && !DwcNet_IsValidUnicastOctet(cfg + 200) && !DwcNet_IsValidUnicastOctet(cfg + 204)) return 0;
    if (cfg[0xf5] == 0) {
        if (!DwcNet_IsValidUnicastOctet(cfg + 192)) return 0;
        if (!DwcNet_IsValidUnicastOctet(cfg + 196)) return 0;
        if (!DwcNet_HasNonZeroHostBits(cfg + 192, cfg + 240)) return 0;
    }
    return 1;
}
