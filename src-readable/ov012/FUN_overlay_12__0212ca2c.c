// FUN_overlay_12__0212ca2c - readable. matched: src/ov012/FUN_overlay_12__0212ca2c.c
/* Draw a control-code string onto the secondary facility text canvas. */
#define OV_SELF_0212CA2C
#include "psz_ov012_b.h"

void CityFacB_TextMgr_DrawSubControlStr(const char *text, int x, int y, int mode) {
    char *ptr=g_CityFacB_TextMgrPtr;
    if(ptr)TextLayer_DrawControlStr(ptr+64,text,x,y,mode);
}
