// FUN_overlay_12__02135924 - readable. matched: src/ov012/FUN_overlay_12__02135924.c
/* Open the shop-sell UI, spawning the stock pricer, info window, and sellable item list. */
#define OV_SELF_02135924
#include "psz_ov012_c.h"

void CityFacC_ShopSell_Open(u32 *self, void *owner, u32 value)
{
    Cfg config;
    *self = value;
    CityFacC_ShopStock_Create(value);
    CityFacC_ShopInfoWin_CreateStandard(owner, 2);
    if (g_CityFacC_ShopInfoWinInst) {
        *(void *(**)(int))(g_CityFacC_ShopInfoWinInst + 372) = CityFacC_ShopSell_LookupMsg;
    }
    config = g_CityFacC_ShopSellListCfg;
    CityFacC_ShopList_Create(owner, &config, 1, 0, 1);
    CityFacC_ShopBg_LoadMainBg(self + 1, 0);
    CityFacC_ShopUi_DrawHeaderDefault(CityFacC_ShopMsg_LookupEntry(self + 3, 5));
    CityFacC_ShopUi_DrawFooterText(CityFacC_ShopMsg_LookupEntry(self + 3, 13));
    QuestBanner_CreateGlobal();
}
