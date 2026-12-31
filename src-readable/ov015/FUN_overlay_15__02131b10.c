// FUN_overlay_15__02131b10 - readable. matched: src/ov015/FUN_overlay_15__02131b10.c
/* Format the active profile gateway IP as four 3-digit decimal fields. */
#define OV_SELF_02131B10
#include "psz_ov015_b.h"

int WifiPlayB_FormatProfileGatewayStr(char *out) {
    unsigned char *p=g_WifiPlayB_NvramCtx+1220;
    return G10_Sprintf(out, g_WifiPlayB_Ipv4FmtStr, p[0], p[1], p[2], p[3]);
}
