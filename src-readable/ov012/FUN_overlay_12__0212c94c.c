// FUN_overlay_12__0212c94c - readable. matched: src/ov012/FUN_overlay_12__0212c94c.c
/* Draw a wide UTF-16 string onto the primary facility text canvas. */
#define OV_SELF_0212C94C
#include "psz_ov012_b.h"

void CityFacB_TextMgr_DrawMainWideStr(const void *text, int x, int y, int mode) {
    char *ptr=g_CityFacB_TextMgrPtr;
    if(ptr&&text)TextLayer_DrawWideStr(ptr+4,text,x,y,mode);
}
