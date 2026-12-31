// FUN_overlay_12__02127ab8 - readable. matched: src/ov012/FUN_overlay_12__02127ab8.c
/* Lazily load the two Custom Shop UI sprite sub-assets. */
#define OV_SELF_02127AB8
#include "psz_ov012_b.h"

void CityFacB_CustomMenu_LoadSprites(int *ctx) {
    if(ctx[2]==-1)ctx[2]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),g_CityFacB_CustomBtnCharPath,g_CityFacB_CustomBtnPlttPath,1);
    if(ctx[3]==-1)ctx[3]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),g_CityFacB_CustomBannerCharPath,g_CityFacB_CustomBannerPlttPath,1);
}
