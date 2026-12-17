// FUN_overlay_12__02134bdc - readable. matched: src/ov012/FUN_overlay_12__02134bdc.c
/* Open the shop-buy UI, spawning the stock generator, item info window, and shop list panel. */
#define OV_SELF_02134BDC
#include "psz_ov012_c.h"

void CityFacC_ShopBuy_Open(unsigned *self, void *parent, int mode)
{
    Config config;
    void *cur_panel;
    int special,count;
    self[0]=mode;
    CityFacC_ShopStock_Create(mode);
    CityFacC_ShopInfoWin_CreateStandard(parent,2);
    cur_panel=g_CityFacC_ShopInfoWinInst;
    if(cur_panel)*(const char *(**)(int))(OV_CPTR(cur_panel)+372)=CityFacC_ShopUi_DrawHeaderAlt;
    if(CityFacC_ShopStock_GetShopKind()==4)special=1;else special=0;
    if(special)count=2;else count=1;
    config=*(const Config *)((unsigned int)g_CityFacC_ShopBuyListCfg);
    config.words[6]=count;
    CityFacC_ShopList_Create(parent,&config,1,special,1);
    CityFacC_ShopBg_LoadMainBg(self+1,1);
    CityFacC_ShopUi_DrawShopTitleAndHelp(self);
    QuestBanner_CreateGlobal();
}
