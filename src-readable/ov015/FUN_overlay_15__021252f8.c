// FUN_overlay_15__021252f8 - readable. matched: src/ov015/FUN_overlay_15__021252f8.c
/* Load a localized compressed asset and pass it to a VRAM loader. */
#define OV_SELF_021252F8
#define OV015A_V_WIFIPLAYA_RESOLVELOCALIZEDPATH_1
#include "psz_ov015_a.h"

void WifiPlayA_LoadAssetWithCallback(const char *path,void (*loader)(void *,int,unsigned)){
    unsigned size;
    void *data=WifiPlayB_AssetLoadDecompress(WifiPlayA_ResolveLocalizedPath(path),&size,4);
    AT1_DC_FlushRange(data,size);
    loader(data,0,size);
    WifiPlayB_AssetRelease(data);
}
