// FUN_overlay_12__02132410 - readable. matched: src/ov012/FUN_overlay_12__02132410.c
/* Clear all 4 category tabs in the global shop list panel and flag a full redraw. */
#define OV_SELF_02132410
#include "psz_ov012_c.h"

void CityFacC_ShopList_ClearAllTabs(void)
{
    unsigned char *ptr=g_CityFacC_ShopListInst;
    int idx;
    if(ptr) {
        for(idx=0;idx<4;idx++)CityFacC_ShopList_ClearTab(ptr+196+idx*4012);
        *OV012C_S32PTR((ptr+116))=1;
        *OV012C_S32PTR((ptr+120))=1;
    }
}
