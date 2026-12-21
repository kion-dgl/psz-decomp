// FUN_overlay_15__02135f78 - readable. matched: src/ov015/FUN_overlay_15__02135f78.c
/* Release OBJ VRAM allocation and return the text canvas node to its pool. */
#define OV_SELF_02135F78
#include "psz_ov015_b.h"

void WifiPlayB_DestroyObjTextCanvas(unsigned int *p) {
    WifiPlayB_FreeObjVramBlock(OV_VPTR(p[10]));
    WifiPlayB_RingQueuePush(OV_VPTR((g_WifiPlayB_TextCanvasMgr)[412]), p);
}
