// FUN_overlay_15__02136094 - readable. matched: src/ov015/FUN_overlay_15__02136094.c
/* Flush dirty main or sub BG0 character buffer to VRAM and clear dirty flag. */
#define OV_SELF_02136094
#include "psz_ov015_b.h"

void WifiPlayB_FlushBgTextCanvasTask(void *unused, unsigned char *dirty) {
    if(*dirty) {
        if(dirty==OV_U8PTR(((g_WifiPlayB_TextCanvasMgr)+1660))) {
            AT1_DC_FlushRange(*OV015B_VPPTR(((g_WifiPlayB_TextCanvasMgr)+1592)), 24576);
            GX_LoadBG0Char(*OV015B_VPPTR(((g_WifiPlayB_TextCanvasMgr)+1592)), 0, 24576);
        } else {
            AT1_DC_FlushRange(*OV015B_VPPTR(((g_WifiPlayB_TextCanvasMgr)+1640)), 12288);
            GXS_LoadBG0Char(*OV015B_VPPTR(((g_WifiPlayB_TextCanvasMgr)+1640)), 12288, 12288);
        }
        *dirty=0;
    }
}
