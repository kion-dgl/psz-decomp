// FUN_overlay_15__02136100 - readable. matched: src/ov015/FUN_overlay_15__02136100.c
/* Stop BG0 flush task, clear BG0 char VRAM, and free backing buffer. */
#define OV_SELF_02136100
#include "psz_ov015_b.h"

void WifiPlayB_DestroyBgTextCanvas(char *p) {
    WifiPlayB_DestroyTaskImmediate(1, *OV015B_VPPTR((p+44)));
    if(p==g_WifiPlayB_TextCanvasMgr+ 1552)AT1_MI_CpuFill16(0, G10_GxMainBg0CharPtr(), 0x6000);
    else AT1_MI_CpuFill16(0, G10_GxMainBg0CharPtr(), 0x3000);
    WifiPlayB_HeapFreeSlot(p+40);
}
