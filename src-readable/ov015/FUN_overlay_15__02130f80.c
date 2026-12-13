// FUN_overlay_15__02130f80 - readable. matched: src/ov015/FUN_overlay_15__02130f80.c
/* Allocate 1536-byte BG palette shadow buffer and start VBlank upload task. */
#define OV_SELF_02130F80
#include "psz_ov015_b.h"

void WifiPlayB_InitPalBuffer(const void *src) {
    unsigned char *p=WifiPlayB_HeapCalloc(1544, 4);
    void *task;
    *OV015B_VPPTR(g_WifiPlayB_PalMgr)=p;
    MI_CpuCopyFast(src, p+4, 1536);
    task=WifiPlayB_SpawnTask(1, OV_VPTR(g_WifiPlayB_PalUploadThumbAddr), 0, 120);
    **OV015B_VPPPTR(g_WifiPlayB_PalMgr)=task;
}
