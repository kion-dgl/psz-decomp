// FUN_overlay_12__02132444 - readable. matched: src/ov012/FUN_overlay_12__02132444.c
/* Reset scroll offset and cursor selection to zero across all 4 shop list tabs. */
#define OV_SELF_02132444
#include "psz_ov012_c.h"

void CityFacC_ShopList_ResetTabScrolls(void)
{
    char *ptr=g_CityFacC_ShopListInst;
    int idx;
    if(ptr)for(idx=0;idx<4;idx++) {
        *OV012C_U32PTR((ptr+idx*0xfac+ 4200))=0;
        *OV012C_U32PTR((ptr+idx*0xfac+ 4204))=0;
    }
}
