// FUN_overlay_15__021328b0 - readable. matched: src/ov015/FUN_overlay_15__021328b0.c
/* Load subscreen banner BG1 tilemap resource and queue VBlank DMA task. */
#define OV_SELF_021328B0
#include "psz_ov015_b.h"

void WifiPlayB_LoadBannerBgScr(int index) {
    void *p=WifiPlayB_FormatAssetPath(g_WifiPlayB_BannerBgScrNames[index]);
    g_WifiPlayB_BannerCtx=WifiPlayB_LoadAssetFile(p, 0, 4);
    WifiPlayB_SpawnTask(1, OV_U32(WifiPlayB_UploadBannerBgTask), 0, 120);
}
