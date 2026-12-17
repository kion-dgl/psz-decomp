// FUN_overlay_15__02131a3c - readable. matched: src/ov015/FUN_overlay_15__02131a3c.c
/* Parse a 12-char padded IPv4 string into the active profile subnet field. */
#define OV_SELF_02131A3C
#include "psz_ov015_b.h"

void WifiPlayB_SetProfileSubnetStr(void *input) {
    char *global=g_WifiPlayB_NvramCtx;
    WifiPlayB_ParseIpv4Octets(input, global+ 1264);
}
