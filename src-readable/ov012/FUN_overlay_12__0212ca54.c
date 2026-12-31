// FUN_overlay_12__0212ca54 - readable. matched: src/ov012/FUN_overlay_12__0212ca54.c
/* Clear the entire secondary facility text canvas surface. */
#define OV_SELF_0212CA54
#include "psz_ov012_b.h"

void CityFacB_TextMgr_ClearSub(void) {
    char *object=g_CityFacB_TextMgrPtr;
    if(object) TextBoxCanvas_ClearSurface(object+ 64,0);
}
