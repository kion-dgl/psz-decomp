// FUN_overlay_15__021313b4 - readable. matched: src/ov015/FUN_overlay_15__021313b4.c
/* Store pressed arrow button code and set corresponding scrollbar state. */
#define OV_SELF_021313B4
#include "psz_ov015_b.h"

void WifiPlayB_SetScrollArrowState(unsigned int mode) {
    unsigned char *p=g_WifiPlayB_ScrollBar;
    p[28]=mode;
    (g_WifiPlayB_ScrollBar)[29]=mode==2?4:6;
}
