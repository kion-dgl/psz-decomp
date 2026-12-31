// FUN_overlay_15__02131a6c - readable. matched: src/ov015/FUN_overlay_15__02131a6c.c
/* Parse a 12-char padded IPv4 string into the active profile primary DNS. */
#define OV_SELF_02131A6C
#include "psz_ov015_b.h"

void WifiPlayB_SetProfileDns1Str(void *input) {
    char *global=g_WifiPlayB_NvramCtx;
    WifiPlayB_ParseIpv4Octets(input, global+ 1224);
}
