// FUN_overlay_15__02131a54 - readable. matched: src/ov015/FUN_overlay_15__02131a54.c
/* Parse a 12-char padded IPv4 string into the active profile gateway field. */
#define OV_SELF_02131A54
#include "psz_ov015_b.h"

void WifiPlayB_SetProfileGatewayStr(void *input) {
    char *global=g_WifiPlayB_NvramCtx;
    WifiPlayB_ParseIpv4Octets(input, global+ 1220);
}
