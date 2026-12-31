// FUN_overlay_12__02134090 - readable. matched: src/ov012/FUN_overlay_12__02134090.c
/* Load either the extended stat-panel sprite bank or the standard ItemInfoWin graphics. */
#define OV_SELF_02134090
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_LoadPanelGfx(int *obj)
{
    if(obj[88])obj[18]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(g_CityFacC_StatPanelAssetName),OV_VPTR(g_CityFacC_StatPanelAssetGroup),2);
    else {
        Res2d_LoadIndexedPalette(G2dResMgr_GetInstance(),OV_VPTR(g_CityFacC_StatPanelPalGroup),2);
        ItemInfoWin_Create();
    }
}
