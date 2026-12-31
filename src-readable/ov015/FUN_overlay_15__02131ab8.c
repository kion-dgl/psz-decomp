// FUN_overlay_15__02131ab8 - readable. matched: src/ov015/FUN_overlay_15__02131ab8.c
/* Format the active profile IPv4 address as four 3-digit decimal fields. */
#define OV_SELF_02131AB8
#include "psz_ov015_b.h"

int WifiPlayB_FormatProfileIpStr(char *out) {
    unsigned char *p=g_WifiPlayB_NvramCtx+1216;
    return G10_Sprintf(out, g_WifiPlayB_Ipv4FmtStr, p[0], p[1], p[2], p[3]);
}
