// FUN_overlay_12__02129c70 - readable. matched: src/ov012/FUN_overlay_12__02129c70.c
/* Measure pixel width of a single-byte string at 5px per character. */
#define OV_SELF_02129C70
#include "psz_ov012_b.h"

int CityFacB_TradeLobby_MeasureAsciiWidth(const signed char *ctx) {
    int width=0,i;
    if(ctx)for(i=0;i<256;) {
        if(!*ctx)break;
        width+=5;
        i++;
        ctx++;
    }
    return width;
}
