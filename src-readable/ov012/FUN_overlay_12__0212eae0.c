// FUN_overlay_12__0212eae0 - readable. matched: src/ov012/FUN_overlay_12__0212eae0.c
/* Manage BG loading and exit cleanup for the Quest Record sub-view. */
#define OV_SELF_0212EAE0
#include "psz_ov012_b.h"

void CityFacB_QuestCatalog_OnStateChange(int *obj) {
    if(obj[16]==0) {
        CityFacB_TextMgr_ClearMain();
        CityFac_GfxBank_LoadGroup(0);
        CityFac_GfxBank_LoadGroup(1);
        CityFac_GfxBank_LoadGroup(4);
        CityFacB_BgMgr_LoadMainBg3(OV012B_SYM_VPTR(g_CityFacB_CatalogListBgAsset));
        obj[134]=1;
        obj[16]=1;
    } else if(obj[16]==2) {
        CityFac_GfxBank_FlushAll();
        CityFacB_CatalogUi_UnloadWifiIcon();
        Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(),OV012B_SYM_VPTR(g_CityFacB_QuestCatalogSubBgPath),2);
        g_CityFacB_CatalogUiState=-1;
        CityFac_Task_MarkDone(obj);
    }
}
