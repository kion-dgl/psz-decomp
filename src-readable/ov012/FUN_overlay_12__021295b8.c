// FUN_overlay_12__021295b8 - readable. matched: src/ov012/FUN_overlay_12__021295b8.c
/* Draw the deposit or withdraw Meseta header string onto the text canvas. */
#define OV_SELF_021295B8
#include "psz_ov012_b.h"

void CityFacB_StorageMesetaPanel_DrawHeader(int *ctx, void *resources) {
    if(!ctx[1])CityFacB_TextMgr_DrawMainControlStr(CityFacB_ResBlock_LookupMsg(resources,2),11,32,2);
    else CityFacB_TextMgr_DrawMainControlStr(CityFacB_ResBlock_LookupMsg(resources,3),11,32,2);
}
