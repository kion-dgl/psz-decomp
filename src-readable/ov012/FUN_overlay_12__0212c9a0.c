// FUN_overlay_12__0212c9a0 - readable. matched: src/ov012/FUN_overlay_12__0212c9a0.c
/* Clear the entire primary facility text canvas surface. */
#define OV_SELF_0212C9A0
#include "psz_ov012_b.h"

void CityFacB_TextMgr_ClearMain(void) {
    char *object=g_CityFacB_TextMgrPtr;
    if(object) TextBoxCanvas_ClearSurface(object+4,0);
}
