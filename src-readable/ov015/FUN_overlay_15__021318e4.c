// FUN_overlay_15__021318e4 - readable. matched: src/ov015/FUN_overlay_15__021318e4.c
/* Copy 32-byte SSID into the active profile and mark it valid. */
#define OV_SELF_021318E4
#include "psz_ov015_b.h"

void WifiPlayB_SetProfileSsid(const void *source) {
    char **g=g_WifiPlayB_NvramCtx;
    AT1_MI_CpuCopy8(source, *g+1088, 32);
    (*g)[1255]=0;
}
