// FUN_overlay_15__0213149c - readable. matched: src/ov015/FUN_overlay_15__0213149c.c
/* Compute the bounding rectangle for a scrollbar hit-test region. */
#define OV_SELF_0213149C
#include "psz_ov015_b.h"

void WifiPlayB_GetScrollRegionRect(unsigned int region, unsigned short *out) {
    unsigned char **g=g_WifiPlayB_ScrollBar;
    out[0]=*OV_U16PTR((*g+16));
    out[2]=out[0]+12;
    switch(region) {
    case 1:
        out[1]=*OV_U16PTR((*g+18))+(*g)[26];
        out[3]=out[1]+g_WifiPlayB_ScrollThumbHeights[(*g)[27]];
        break;
    case 2:
        out[1]=*OV_U16PTR((*g+18))-13;
        out[3]=*OV_U16PTR((*g+18));
        break;
    case 3:
        out[1]=*OV_U16PTR((*g+18))+(*g)[25];
        out[3]=out[1]+13;
        break;
    case 4:
        out[1]=*OV_U16PTR((*g+18));
        out[3]=out[1]+(*g)[25];
        break;
    }
}
