// FUN_overlay_12__02133b2c - readable. matched: src/ov012/FUN_overlay_12__02133b2c.c
/* Ensure UI font/gauge assets are ready, initialize text canvases, and fade in the info window. */
#define OV_SELF_02133B2C
#include "psz_ov012_c.h"

void CityFacC_ShopInfoWin_StepState(unsigned *self)
{
    Config first,second,third;
    void *cur_resources;
    if(self[16]==0){
        cur_resources=G8PopupFont_GetBank();
        if(G9UiTexMgr_GetGaugeCtx(cur_resources)==-1){QuestOverlay_EnsureLoaded(G8PopupFont_GetBank());self[91]=1;}
        if(G9UiTexMgr_GetIconCtx(cur_resources)==-1){QuestSpriteCache_EnsureBattle(G8PopupFont_GetBank());self[92]=1;}
        first=*(Config *)((unsigned int)g_CityFacC_InfoWinCanvasCfg0 + 0u);
        TextCanvas_InitFromDesc(self+19,&first);TextBoxCanvas_ClearSurface(self+19,0);
        second=*(Config *)((unsigned int)g_CityFacC_InfoWinCanvasCfg1 + 0u);
        TextCanvas_InitFromDesc(self+34,&second);TextBoxCanvas_ClearSurface(self+34,0);
        third=*(Config *)((unsigned int)g_CityFacC_InfoWinCanvasCfg2 + 0u);
        TextCanvas_InitFromDesc(self+49,&third);TextBoxCanvas_ClearSurface(self+49,0);
        third.words[5]=2081;
        TextCanvas_InitFromDesc(self+64,&third);TextBoxCanvas_ClearSurface(self+64,0);
        CityFacC_ShopInfoWin_LoadPanelGfx(self);
        self[17]=G10_GfxLoadSubAsset(G2dResMgr_GetInstance(),OV_VPTR(((unsigned int)g_CityFacC_InfoWinFrameAssetName + 0u)),OV_VPTR(((unsigned int)g_CityFacC_InfoWinFrameAssetGroup + 0u)),2);
        if(!self[87])CityFacC_FacTask_StartFadeIn(self,2);
        self[16]=1;
    }
}
