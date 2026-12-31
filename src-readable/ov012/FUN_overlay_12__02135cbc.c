// FUN_overlay_12__02135cbc - readable. matched: src/ov012/FUN_overlay_12__02135cbc.c
/* Destroy shop-sell stock/info subobjects and free the global shop-sell singleton. */
#define OV_SELF_02135CBC
#include "psz_ov012_c.h"

void CityFacC_ShopSell_DestroyGlobal(void)
{
    char *cur_self;
    CityFacC_ShopStock_Destroy();
    CityFacC_ShopInfoWin_DestroyGlobal();
    cur_self=g_CityFacC_ShopSellInst;
    if(cur_self) {
        if(cur_self) {
            CityFacC_ShopBg_ClearMainBg3(cur_self+4);
            CityFacC_ShopMsg_UnloadBank(cur_self+12);
            CityFacC_ShopBg_Dtor(cur_self+4);
            psz_delete(cur_self);
        }
        g_CityFacC_ShopSellInst=0;
    }
    QuestBanner_DestroyGlobal();
}
