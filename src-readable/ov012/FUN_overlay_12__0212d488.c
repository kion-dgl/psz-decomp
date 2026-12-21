// FUN_overlay_12__0212d488 - readable. matched: src/ov012/FUN_overlay_12__0212d488.c
/* Draw the standard list scrollbar on either the top or bottom screen. */
#define OV_SELF_0212D488
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawListScrollbar(void *ctx, int mode) {
    int start=0x41000,end=0x84000;
    if(mode) {
        start+=0xc0000;
        end+=0xc0000;
    }
    CityFacB_CatalogUi_DrawScrollbarCore(start,end,0xe2000,ctx);
}
