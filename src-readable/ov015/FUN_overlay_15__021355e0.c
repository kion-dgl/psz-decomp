// FUN_overlay_15__021355e0 - readable. matched: src/ov015/FUN_overlay_15__021355e0.c
/* Free an asset allocation and return its handle slot to the loader queue. */
#define OV_SELF_021355E0
#include "psz_ov015_b.h"

void WifiPlayB_FreeAssetFile(void *resource){
    char *manager;
    WifiPlayB_HeapFreeSlot(&resource);
    manager=g_WifiPlayB_AssetLoaderCtx;
    WifiPlayB_RingQueuePush(*OV015B_VPPTR((manager+132)),OV_U32(resource));
}
