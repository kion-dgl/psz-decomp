// FUN_overlay_15__02137050 - readable. matched: src/ov015/FUN_overlay_15__02137050.c
/* Unlink an OBJ VRAM block node and return it to its screen free pool. */
#define OV_SELF_02137050
#include "psz_ov015_b.h"

void WifiPlayB_FreeObjVramBlock(void *task) {
    unsigned char *base;
    int index=0;
    WifiPlayB_ListUnlinkNode(task);
    base=g_WifiPlayB_ObjVramBanks;
    if(OV_U32(task)>=OV_U32((base+416)))index=1;
    WifiPlayB_RingQueuePush(*OV015B_VPPTR((base+index*416+412)), task);
}
