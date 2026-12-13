// FUN_overlay_15__02130ff4 - readable. matched: src/ov015/FUN_overlay_15__02130ff4.c
/* Copy rectangular palette rows into the shadow buffer with 64-byte stride. */
#define OV_SELF_02130FF4
#include "psz_ov015_b.h"

void WifiPlayB_CopyPalRect(const unsigned char *src, int index, int width, int rows) {
    unsigned char *d=g_WifiPlayB_PalMgr+4+index*2;
    int i;
    for(i=0; i<rows; i++, src+=64, d+=64)AT1_MI_CpuCopy16(src, d, width*2);
}
