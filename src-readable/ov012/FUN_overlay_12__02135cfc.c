// FUN_overlay_12__02135cfc - readable. matched: src/ov012/FUN_overlay_12__02135cfc.c
/* Construct the Photon Collector exchange controller, loading UI sprites, info window, and list. */
#define OV_SELF_02135CFC
#include "psz_ov012_c.h"

void *CityFacC_PhotonColl_Ctor(unsigned *self, void *parent)
{
    Config config;
    self[0]=0;
    CityFacC_ShopBg_Ctor(self+1);
    CityFacC_ShopMsg_LoadBank(self+2);
    self[3]=-1;
    ItemIdKey_Clear(self+4);
    self[6]=0;
    BattleItemEntry_Clear(self+7);
    CityFacC_ShopBg_LoadMainBg(self+1,1);
    CityFacC_TextCanvas_Create(0);CityFacC_SpriteMgr_Create(0);
    CityFacC_ShopUi_InitSprites();QuestBanner_CreateGlobal();
    CityFacC_ShopInfoWin_CreateStandard(parent,2);
    config=*(const Config *)((unsigned int)g_CityFacC_PhotonCollListCfg);
    CityFacC_ShopList_Create(parent,&config,1,1,1);
    CityFacC_ShopList_IsBusy();CityFacC_PhotonColl_PopulateList(self);
    CityFacC_ShopUi_DrawHeaderDefault(CityFacC_ShopMsg_LookupEntry(self+2,10));
    CityFacC_ShopUi_DrawFooterText(CityFacC_ShopMsg_LookupEntry(self+2,15));
    return self;
}
