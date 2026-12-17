// FUN_overlay_15__021328e4 - readable. matched: src/ov015/FUN_overlay_15__021328e4.c
/* Flush cache, load subscreen BG1 tilemap, free resource, and remove task. */
#define OV_SELF_021328E4
#include "psz_ov015_b.h"

void WifiPlayB_UploadBannerBgTask(void *task,unsigned unused){
    void **global=g_WifiPlayB_BannerCtx;
    AT1_DC_FlushRange(*global,1536);
    GXS_LoadBG1Scr(*global,0,1536);
    WifiPlayB_FreeAssetFile(*global);
    WifiPlayB_QueueTaskRemoval(1,OV_U32(task));
}
