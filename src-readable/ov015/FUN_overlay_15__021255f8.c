// FUN_overlay_15__021255f8 - readable. matched: src/ov015/FUN_overlay_15__021255f8.c
/* Load a sub-BG tilemap screen and schedule its VRAM transfer. */
#define OV_SELF_021255F8
#define OV015A_V_WIFIPLAYB_ASSETLOADDECOMPRESS_1
#define OV015A_V_WIFIPLAYB_TASKCREATE_2
#include "psz_ov015_a.h"

void WifiPlayA_LoadSubBgScreen(int index) {
    void *p=WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(g_WifiPlayA_SubBgScreenPaths[index]),0,4);
    MI_CpuCopyFast(p,g_WifiPlayA_SubBgScreenBuf,192);
    WifiPlayB_AssetRelease(p);
    WifiPlayB_TaskCreate(1,OV_VPTR(((unsigned int)WifiPlayA_SubBgUploadTask)),0,120);
}
