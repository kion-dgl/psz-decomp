// FUN_overlay_12__0212e240 - readable. matched: src/ov012/FUN_overlay_12__0212e240.c
/* Destroy the Item Collection sub-view and free its heap allocation. */
#define OV_SELF_0212E240
#include "psz_ov012_b.h"

void *CityFacB_ItemCatalog_Delete(unsigned int *ctx) {
    ctx[0]=OV012B_SYM_U32(g_CityFacB_ItemCatalogVtbl);
    CityFacB_TextMgr_ClearMain();
    CityFac_Task_Dtor(ctx);
    psz_free_secondary(ctx);
    return ctx;
}
