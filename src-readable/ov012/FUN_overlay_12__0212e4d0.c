// FUN_overlay_12__0212e4d0 - readable. matched: src/ov012/FUN_overlay_12__0212e4d0.c
/* Load BG/sprite assets on entry and flush graphics on exit. */
#define OV_SELF_0212E4D0
#include "psz_ov012_b.h"

void CityFacB_ItemCatalog_OnStateChange(int *obj) {
    if(obj[16]==0) {
        CityFacB_TextMgr_ClearMain();
        CityFac_GfxBank_LoadGroup(0);
        CityFac_GfxBank_LoadGroup(1);
        CityFac_GfxBank_LoadGroup(4);
        CityFacB_BgMgr_LoadMainBg3(OV012B_SYM_VPTR(g_CityFacB_CatalogListBgAsset));
        CityFac_Task_StartFade(obj,1);
        g_CityFacB_CatalogUiState=obj[2];
        obj[16]=1;
    } else if(obj[16]==2) {
        CityFac_GfxBank_FlushAll();
        g_CityFacB_CatalogUiState=-1;
        CityFac_Task_MarkDone(obj);
    }
}
