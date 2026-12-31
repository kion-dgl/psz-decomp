// FUN_overlay_15__02136368 - readable. matched: src/ov015/FUN_overlay_15__02136368.c
/* Set the main or sub dirty flag corresponding to the given BG0 canvas. */
#define OV_SELF_02136368
#include "psz_ov015_b.h"

void WifiPlayB_MarkBgCanvasDirty(void *record) {
    char *p=g_WifiPlayB_TextCanvasMgr;
    if(record==p+ 1552)p[0x67c]=1;
    else p[0x67d]=1;
}
