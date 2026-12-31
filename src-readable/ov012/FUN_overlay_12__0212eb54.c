// FUN_overlay_12__0212eb54 - readable. matched: src/ov012/FUN_overlay_12__0212eb54.c
/* Initialize the sub-screen canvas and load Quest preview sprite sub-assets. */
#define OV_SELF_0212EB54
#include "psz_ov012_b.h"

void CityFacB_QuestPreview_LoadAssets(int *ctx) {
    CityFacB_TextMgr_InitSubCanvas();
    ctx[0]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),g_CityFacB_QuestPreviewCharPath,g_CityFacB_QuestPreviewPlttPath,2);
    ctx[1]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),g_CityFacB_QuestPortraitCharPath,g_CityFacB_QuestPortraitPlttPath,2);
}
