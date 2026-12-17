// FUN_overlay_12__021355ec - readable. matched: src/ov012/FUN_overlay_12__021355ec.c
/* Step the shop scene state machine across menu selection, buy/sell subflows, and fade-out. */
#define OV_SELF_021355EC
#include "psz_ov012_c.h"

int CityFacC_ShopScene_Update(int *ctx, int mode)
{
    int cur_selection;
    CityFacC_ShopUi_DrawFacilityIcon(mode);
    StageObjTarget_Dispatch();
    CityFacC_ShopScene_DrawMenuButtons(ctx);
    CityFacC_ShopScene_DrawMenuLabels(ctx);
    switch ((unsigned)ctx[3]) {
    case 1:
        if (Pad_IsRepeatPressed(2)) {
            StageAudio_PlayCue(0, 1, 0, 0, -1);
            ctx[2] = ctx[3];
            ctx[3] = 3;
            return 1;
        }
        if (CityFacC_ShopScene_PollMenuInput(ctx)) {
            ScreenFade_Start(1, 2, 0);
            ctx[2] = ctx[3];
            ctx[3] = 0;
        }
        break;
    case 2:
        if (ctx[5] == 0) {
            if (!CityFacC_ShopBuy_Update(CityFacC_ShopBuy_GetGlobal())) { ctx[2] = ctx[3]; ctx[3] = 0; }
        } else if (!CityFacC_ShopSell_Update(CityFacC_ShopSell_GetGlobal())) { ctx[2] = ctx[3]; ctx[3] = 0; }
        break;
    case 0:
        if (ScreenFade_IsAnyActive()) break;
        if (ctx[2] == 2) {
            if (ctx[5] == 0) CityFacC_ShopBuy_DestroyGlobal();
            else CityFacC_ShopSell_DestroyGlobal();
            CityFacC_SpriteMgr_UnloadSlot(0);
            CityFacC_SpriteMgr_UnloadSlot(1);
            CityFacC_SpriteMgr_UnloadSlot(5);
            CityFacC_ShopScene_LoadAssets(ctx);
            ctx[2] = ctx[3];
            ctx[3] = 1;
            ScreenFade_Start(1, 1, 0);
        } else if (ctx[2] == 1) {
            CityFacC_ShopScene_UnloadAssets(ctx);
            cur_selection = 3;
            switch (mode) {
            case 7: cur_selection = 5; break;
            case 8: cur_selection = 6; break;
            }
            if (ctx[5] == 0) {
                CityFacC_ShopBuy_CreateGlobal();
                CityFacC_ShopBuy_Open(CityFacC_ShopBuy_GetGlobal(), g_CityFacC_ShopControlState, cur_selection);
            } else {
                CityFacC_ShopSell_CreateGlobal();
                CityFacC_ShopSell_Open(CityFacC_ShopSell_GetGlobal(), g_CityFacC_ShopControlState, cur_selection);
            }
            ctx[2] = ctx[3];
            ctx[3] = 2;
            ScreenFade_Start(1, 1, 0);
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}
