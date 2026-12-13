// FUN_overlay_12__0212c920 - readable. matched: src/ov012/FUN_overlay_12__0212c920.c
/* Draw a dispatched tagged string onto the primary facility text canvas. */
#define OV_SELF_0212C920
#include "psz_ov012_b.h"

void CityFacB_TextMgr_DrawMainDispatchStr(const void *text, int x, int y, int mode) {
    char *ptr=g_CityFacB_TextMgrPtr;
    if(ptr&&text)TextLayer_DispatchStr(ptr+4,text,x,y,mode);
}
