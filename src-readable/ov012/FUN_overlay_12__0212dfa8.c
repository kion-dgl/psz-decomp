// FUN_overlay_12__0212dfa8 - readable. matched: src/ov012/FUN_overlay_12__0212dfa8.c
/* Load the Collector hub BG, banner, and menu button sprite assets. */
#define OV_SELF_0212DFA8
#include "psz_ov012_b.h"

void CityFacB_CatalogHub_SetupScreen(int *obj) {
    int enabled=1;
    CityFacB_BgMgr_Create();
    CityFacB_TextMgr_ClearMain();
    obj[26]=0;
    CityFac_UiHeader_DrawBanner(CityFacB_CatalogMgr_LookupMsg(0,21));
    CityFac_GfxBank_LoadGroup(4);
    obj[25]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(g_CityFacB_CatalogHubBtnCharPath),OV_VPTR(g_CityFacB_CatalogHubBtnPlttPath),enabled);
    if(obj[16]==2)CityFacB_BgMgr_LoadMainBg3(OV_VPTR(g_CityFacB_CatalogHubBgMainAsset));
    if(obj[27]) {
        CityFacB_BgMgr_LoadSubBg3(OV_VPTR(g_CityFacB_CatalogHubBgSubAsset));
        enabled=0;
        obj[27]=enabled;
    }
    CityFac_Task_StartFade(obj,enabled);
    *OV_S32PTR(g_CityFacB_CatalogUiState)=obj[2];
}
