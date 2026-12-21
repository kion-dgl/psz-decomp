// FUN_overlay_12__0212e6ec - readable. matched: src/ov012/FUN_overlay_12__0212e6ec.c
/* Release Quest Record preview graphics and destroy its base task. */
#define OV_SELF_0212E6EC
#include "psz_ov012_b.h"

void *CityFacB_QuestCatalog_Dtor(char *ctx) {
    *OV_U32PTR(ctx)=OV012B_SYM_U32(g_CityFacB_QuestCatalogVtbl);
    CityFacB_TextMgr_ClearMain();
    CityFacB_QuestPreview_ReleaseAssets(ctx+544);
    CityFac_Task_Dtor(ctx);
    return ctx;
}
