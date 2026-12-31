// FUN_overlay_12__0212c8f8 - readable. matched: src/ov012/FUN_overlay_12__0212c8f8.c
/* Draw a control-code string onto the primary facility text canvas. */
#define OV_SELF_0212C8F8
#include "psz_ov012_b.h"

void CityFacB_TextMgr_DrawMainControlStr(const char *text, int x, int y, int mode) {
    char *ptr=g_CityFacB_TextMgrPtr;
    if(ptr)TextLayer_DrawControlStr(ptr+4,text,x,y,mode);
}
