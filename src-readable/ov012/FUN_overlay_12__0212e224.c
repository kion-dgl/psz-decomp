// FUN_overlay_12__0212e224 - readable. matched: src/ov012/FUN_overlay_12__0212e224.c
/* Clear the main text canvas and destroy the Item Collection base task. */
#define OV_SELF_0212E224
#include "psz_ov012_b.h"

void *CityFacB_ItemCatalog_Dtor(unsigned int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_ItemCatalogVtbl);
    CityFacB_TextMgr_ClearMain();
    CityFac_Task_Dtor(self);
    return self;
}
