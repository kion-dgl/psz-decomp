// FUN_overlay_12__0212f5b8 - readable. matched: src/ov012/FUN_overlay_12__0212f5b8.c
/* Load 2D UI sprite banks, palette resources, and background panel for the enemy viewer. */
#define OV_SELF_0212F5B8
#include "psz_ov012_c.h"

void CityFacC_EnemyViewer_LoadUiAssets(char *ctx)
{
    CityFacC_TextCanvas_ReinitSurface();
    CityFacC_SpriteMgr_LoadSlot(0);
    CityFacC_SpriteMgr_LoadSlot(1);
    CityFacC_SpriteMgr_LoadSlot(4);
    *OV012C_S32PTR((ctx+244))=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(((unsigned int)g_CityFacC_EnemyUiAssetName + 0u)),OV_VPTR(((unsigned int)g_CityFacC_EnemyUiAssetGroup + 0u)),2);
    CityFacC_BgPanel_LoadSync(OV_VPTR(((unsigned int)g_CityFacC_BgPanelCommonRes + 0u)));
    CityFacC_BgPanel_SetMode(OV_VPTR(((unsigned int)g_CityFacC_BgPanelListRes + 0u)));
    *OV012C_S32PTR((ctx+248))=1;
    *OV012C_S32PTR((ctx+252))=1;
    *OV012C_S32PTR((ctx+68))=0;
}
