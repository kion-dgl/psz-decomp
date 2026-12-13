// FUN_overlay_15__021318ac - readable. matched: src/ov015/FUN_overlay_15__021318ac.c
/* Return pointer to the active working Wi-Fi connection profile buffer. */
#define OV_SELF_021318AC
#include "psz_ov015_b.h"

void *WifiPlayB_GetActiveProfile(void) { return g_WifiPlayB_NvramCtx+ 1024; }
