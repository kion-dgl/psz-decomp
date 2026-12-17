// FUN_overlay_15__02131a84 - readable. matched: src/ov015/FUN_overlay_15__02131a84.c
/* Parse a 12-char padded IPv4 string into the active profile secondary DNS. */
#define OV_SELF_02131A84
#include "psz_ov015_b.h"

void WifiPlayB_SetProfileDns2Str(void *input) {
    char *global=g_WifiPlayB_NvramCtx;
    WifiPlayB_ParseIpv4Octets(input, global+ 1228);
}
