// FUN_overlay_15__021318bc - readable. matched: src/ov015/FUN_overlay_15__021318bc.c
/* Store the active profile auto-IP flag and return the written value. */
#define OV_SELF_021318BC
#include "psz_ov015_b.h"

unsigned int WifiPlayB_SetAutoIpFlag(unsigned int value) {
    char *object=g_WifiPlayB_NvramCtx;
    *OV_U8PTR((object+ 1269))=value;
    return value;
}
