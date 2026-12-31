// FUN_overlay_12__02136ba0 - readable. matched: src/ov012/FUN_overlay_12__02136ba0.c
/* Measure the pixel width and line height of a newline-delimited narrow-font message. */
#define OV_SELF_02136BA0
#include "psz_ov012_c.h"

void CityFacC_FacDialog_MeasureText(int *width, int *height, const signed char *text)
{
    int cur_max=0,i;
    *width=0;
    *height=10;
    for(i=0;i<256;i++) {
        if(text[i]==10) {
            if(cur_max<*width)cur_max=*width;
            *width=0;
            *height+=10;
        } else if(text[i]==0) {
            if(cur_max<*width)cur_max=*width;
            *width=cur_max;
            return;
        } else *width+=5;
    }
}
