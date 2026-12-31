// FUN_overlay_12__0212e710 - readable. matched: src/ov012/FUN_overlay_12__0212e710.c
/* Destroy the Quest Record sub-view and free its heap allocation. */
#define OV_SELF_0212E710
#include "psz_ov012_b.h"

void *CityFacB_QuestCatalog_Delete(unsigned int *ctx) {
    ctx[0]=OV012B_SYM_U32(g_CityFacB_QuestCatalogVtbl);
    CityFacB_TextMgr_ClearMain();
    CityFacB_QuestPreview_ReleaseAssets(OV_CPTR(ctx)+ 544);
    CityFac_Task_Dtor(ctx);
    psz_free_secondary(ctx);
    return ctx;
}
