// FUN_overlay_15__0211f940 - readable. matched: src/ov015/FUN_overlay_15__0211f940.c
/* Check whether a received AOSS token matches the expected peer MAC. */
#define OV_SELF_0211F940
#include "psz_ov015_a.h"

int WifiPlayA_AossVerifyPeerToken(unsigned int value, const void *expected) {
    int status_code = 0;
    int i;
    int any = 0;
    for (i = 0; i < 6; i++) {
        if (g_WifiPlayA_AossPeerMac[i]) {
            any = 1;
            break;
        }
    }
    if (any) { /* note: dangling-else guard */
        if (WifiPlayA_MemCmp(g_WifiPlayA_AossPeerMac, expected, 6)) status_code = 1;
    } else if (value != 4096)
        status_code = 2;
    return status_code;
}
