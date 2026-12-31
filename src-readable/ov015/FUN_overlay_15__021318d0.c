// FUN_overlay_15__021318d0 - readable. matched: src/ov015/FUN_overlay_15__021318d0.c
/* Store the active profile auto-DNS flag and return the written value. */
#define OV_SELF_021318D0
#include "psz_ov015_b.h"

unsigned int WifiPlayB_SetAutoDnsFlag(unsigned int value) {
    char *object=g_WifiPlayB_NvramCtx;
    *OV_U8PTR((object+ 1270))=value;
    return value;
}
