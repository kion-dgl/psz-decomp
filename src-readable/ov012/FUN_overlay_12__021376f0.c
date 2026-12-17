// FUN_overlay_12__021376f0 - readable. matched: src/ov012/FUN_overlay_12__021376f0.c
/* Step the secondary shop scene across root/sub-menu selection, buy/sell flows, and exit. */
#define OV_SELF_021376F0
#include "psz_ov012_c.h"

int CityFacC_AltShop_Update(int *ctx)
{
    int cur_selection;
    CityFacC_ShopUi_DrawFacilityIcon(2);
    StageObjTarget_Dispatch();
    CityFacC_AltShop_DrawMenuButtons(ctx);
    CityFacC_AltShop_DrawMenuLabels(ctx);
    switch ((unsigned int)ctx[3]) {
    case 1:
        if (Pad_IsRepeatPressed(2) && ctx[7] == 0) {
            StageAudio_PlayCue(0, 1, 0, 0, -1);
            ctx[2] = ctx[3]; ctx[3] = 3;
            return 1;
        }
        if (CityFacC_AltShop_PollMenuInput(ctx)) { ScreenFade_Start(1, 2, 0); ctx[2] = ctx[3]; ctx[3] = 0; }
        break;
    case 2:
        if (ctx[7] == 0) {
            if (!CityFacC_ShopSell_Update(CityFacC_ShopSell_GetGlobal())) { ctx[2] = ctx[3]; ctx[3] = 0; }
        } else if (!CityFacC_ShopBuy_Update(CityFacC_ShopBuy_GetGlobal())) { ctx[2] = ctx[3]; ctx[3] = 0; }
        if (ctx[3]) break;
    case 0:
        if (ScreenFade_IsAnyActive()) break;
        if (ctx[2] == 2) {
            if (ctx[7] == 0) CityFacC_ShopSell_DestroyGlobal(); else CityFacC_ShopBuy_DestroyGlobal();
            CityFacC_SpriteMgr_UnloadSlot(0); CityFacC_SpriteMgr_UnloadSlot(1); CityFacC_SpriteMgr_UnloadSlot(5);
            CityFacC_AltShop_LoadAssets(ctx); ctx[2] = ctx[3]; ctx[3] = 1; ScreenFade_Start(1, 1, 0);
        } else if (ctx[2] == 1) {
            CityFacC_AltShop_UnloadAssets(ctx);
            cur_selection = 2;
            switch (ctx[5]) {
            case 0: cur_selection = 0; break;
            case 1: cur_selection = 1; break;
            }
            if (ctx[7] == 1) { CityFacC_ShopBuy_CreateGlobal(); CityFacC_ShopBuy_Open(CityFacC_ShopBuy_GetGlobal(), g_CityFacC_ShopControlState, cur_selection); }
            else { CityFacC_ShopSell_CreateGlobal(); CityFacC_ShopSell_Open(CityFacC_ShopSell_GetGlobal(), g_CityFacC_ShopControlState, cur_selection); }
            ctx[2] = ctx[3]; ctx[3] = 2; ScreenFade_Start(1, 1, 0);
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}
