// FUN_overlay_12__02128338 - readable. matched: src/ov012/FUN_overlay_12__02128338.c
/* Construct the Storage item-transfer panel and populate its item list. */
#define OV_SELF_02128338
#include "psz_ov012_b.h"

void *CityFacB_StorageItemPanel_Ctor(unsigned *self, unsigned *settings, void *resource) {
    void *adapter;
    char *bag;
    Config first,second;
    CityFacB_StoragePanelBase_Ctor(self,settings);
    self[0]=OV012B_SYM_U32(g_CityFacB_StorageItemPanelVtbl);
    self[3]=OV012B_SYM_U32(g_CityFacB_StorageItemCounterVtbl);
    self[4]=0;
    self[5]=0;
    self[6]=0;
    self[7]=0;
    self[12]=0;
    g_CityFacB_StorageItemPanelPtr=self;
    CityFac_UiInput_SetBlocked(0);
    BattleItemEntry_Clear(self+8);
    CityFacB_TextMgr_Create(0);
    CityFac_GfxBank_Create(0);
    CityFac_GfxBank_LoadGroup(3);
    adapter=psz_new(8);
    if(adapter)adapter=CityFacB_StorageMsgAdapter_Ctor(adapter,resource);
    *OV012B_VPPTR((self+6))=adapter;
    CityFac_ItemCard_Create(g_CityFacB_RootTaskPtr,1);
    if(settings[0]==0) {
        first=*OV_PTR(const Config *, OV012B_SYM_U32(g_CityFacB_DepositListCfg));
        CityFac_ItemList_Create(g_CityFacB_RootTaskPtr,&first,1,1,0);
        CityFacB_TextMgr_DrawMainControlStr(CityFacB_ResBlock_LookupMsg(resource,0),8,31,2);
    } else {
        second=*OV_PTR(const Config *, OV012B_SYM_U32(g_CityFacB_WithdrawListCfg));
        CityFac_ItemList_Create(g_CityFacB_RootTaskPtr,&second,1,1,0);
        CityFacB_ItemList_RequestRefresh();
        CityFacB_TextMgr_DrawMainControlStr(CityFacB_ResBlock_LookupMsg(resource,1),8,31,2);
    }
    CityFacB_StorageItemPanel_RebuildList(self);
    if(self[1]==0) {
        if(self[2]==0)bag=EquipBag_GetInstance()+40;
        else bag=EquipBag_GetInstance()+28;
        if(self[2]==0)CityFac_StorageCounter_SyncBag(self+3,bag,2);
        else CityFac_StorageCounter_SyncBag(self+3,bag,1);
    } else
    CityFac_StorageCounter_SyncBag(self+3,EquipBag_GetInstance()+16,0);
    return self;
}
