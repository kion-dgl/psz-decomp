// FUN_overlay_15__02131ae4 - readable. matched: src/ov015/FUN_overlay_15__02131ae4.c
/* Format the active profile subnet mask as four 3-digit decimal fields. */
#define OV_SELF_02131AE4
#include "psz_ov015_b.h"

int WifiPlayB_FormatProfileSubnetStr(char *out) {
    unsigned char *p=g_WifiPlayB_NvramCtx+1264;
    return G10_Sprintf(out, g_WifiPlayB_Ipv4FmtStr, p[0], p[1], p[2], p[3]);
}
