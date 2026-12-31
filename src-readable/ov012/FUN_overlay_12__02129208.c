// FUN_overlay_12__02129208 - readable. matched: src/ov012/FUN_overlay_12__02129208.c
/* Construct the Storage Meseta deposit/withdraw panel and prompt. */
#define OV_SELF_02129208
#include "psz_ov012_b.h"

void *CityFacB_StorageMesetaPanel_Ctor(unsigned *self, void *settings, void *resource) {
    void *adapter;
    int amount,bound,available;
    Config first,second;
    CityFacB_StoragePanelBase_Ctor(self,settings);
    self[0]=OV012B_SYM_U32(g_CityFacB_StorageMesetaPanelVtbl);
    self[3]=0;
    self[4]=0;
    self[5]=OV012B_SYM_U32(g_CityFacB_StorageMesetaCounterVtbl);
    self[6]=0;
    self[7]=0;
    self[8]=0;
    *OV012B_VPPTR(g_CityFacB_StorageMesetaPanelPtr)=self;
    CityFac_UiInput_SetBlocked(0);
    CityFacB_TextMgr_Create(0);
    CityFac_GfxBank_Create(0);
    CityFac_GfxBank_LoadGroup(0);
    CityFac_GfxBank_LoadGroup(1);
    CityFac_GfxBank_LoadGroup(2);
    CityFac_GfxBank_LoadGroup(3);
    adapter=psz_new(8);
    if(adapter)adapter=CityFacB_StorageMsgAdapter_Ctor(adapter,resource);
    *OV012B_VPPTR((self+7))=adapter;
    CityFac_Bg3_ClearAndLoadSync(CityFac_SceneState_IsReady(),OV_VPTR(g_CityFacB_StorageMesetaBgPath));
    if(self[1]==0) {
        amount=*OV_S32PTR((SaveMgr_GetActiveRecord(EquipBag_GetInstance())+ 3316));
        if(self[2]==0)amount=*OV_S32PTR((G8SaveMgr_GetStats(EquipBag_GetInstance())+1600));
        bound=OV_S32((99999999u-OV_UINT(amount)));
        available=*OV_S32PTR((SaveMgr_GetActiveRecord(EquipBag_GetInstance())+52));
        if(available<bound)bound=available;
        first=*OV_PTR(const Config *, g_CityFacB_MesetaDepositCfg);
        first.words[2]=bound;
        first.words[4]=bound;
        CityFac_MesetaPrompt_Create(*OV012B_VPPTR(g_CityFacB_RootTaskPtr),&first);
    } else {
        amount=*OV_S32PTR((SaveMgr_GetActiveRecord(EquipBag_GetInstance())+52));
        bound=OV_S32((99999999u-OV_UINT(amount)));
        available=*OV_S32PTR((SaveMgr_GetActiveRecord(EquipBag_GetInstance())+ 3316));
        if(self[2]==0)available=*OV_S32PTR((G8SaveMgr_GetStats(EquipBag_GetInstance())+1600));
        if(available<bound)bound=available;
        second=*OV_PTR(const Config *, g_CityFacB_MesetaWithdrawCfg);
        second.words[2]=bound;
        CityFac_MesetaPrompt_Create(*OV012B_VPPTR(g_CityFacB_RootTaskPtr),&second);
    }
    CityFacB_StorageMesetaPanel_DrawHeader(self,resource);
    return self;
}
