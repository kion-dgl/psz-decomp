// FUN_overlay_15__02131a9c - readable. matched: src/ov015/FUN_overlay_15__02131a9c.c
/* Copy the 32-byte SSID out of the active profile buffer. */
#define OV_SELF_02131A9C
#include "psz_ov015_b.h"

void WifiPlayB_GetProfileSsid(void *out) {
    AT1_MI_CpuCopy8(g_WifiPlayB_NvramCtx+1088, out, 32);
}
