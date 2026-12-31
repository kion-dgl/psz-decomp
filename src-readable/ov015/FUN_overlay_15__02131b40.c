// FUN_overlay_15__02131b40 - readable. matched: src/ov015/FUN_overlay_15__02131b40.c
/* Format the active profile primary DNS as four 3-digit decimal fields. */
#define OV_SELF_02131B40
#include "psz_ov015_b.h"

int WifiPlayB_FormatProfileDns1Str(char *out) {
    unsigned char *p=g_WifiPlayB_NvramCtx+1224;
    return G10_Sprintf(out, g_WifiPlayB_Ipv4FmtStr, p[0], p[1], p[2], p[3]);
}
