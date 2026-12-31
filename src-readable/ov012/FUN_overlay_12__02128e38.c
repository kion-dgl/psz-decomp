// FUN_overlay_12__02128e38 - readable. matched: src/ov012/FUN_overlay_12__02128e38.c
/* Lazily load the two primary Storage UI sprite sub-assets. */
#define OV_SELF_02128E38
#include "psz_ov012_b.h"

void CityFacB_StorageRes_LoadPrimaryGfx(int *ctx) {
    if(ctx[2]==-1)ctx[2]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV012B_SYM_VPTR0(g_CityFacB_StorageBtnCharPath),OV012B_SYM_VPTR0(g_CityFacB_StorageBtnPlttPath),1);
    if(ctx[3]==-1)ctx[3]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV012B_SYM_VPTR0(g_CityFacB_StorageBannerCharPath),OV012B_SYM_VPTR0(g_CityFacB_StorageBannerPlttPath),1);
}
