// FUN_overlay_12__02134fe0 - readable. matched: src/ov012/FUN_overlay_12__02134fe0.c
/* Deduct Meseta or Photon Drops and add the purchased item(s) to player inventory. */
#define OV_SELF_02134FE0
#include "psz_ov012_c.h"

int CityFacC_ShopBuy_ExecutePurchase(unsigned char *self)
{
    int cur_is_token=CityFacC_ShopStock_GetShopKind()==4;
    if(cur_is_token) {
        unsigned int key;
        char *inv;
        int idx;
        CityFacC_ShopItem_InitPhotonDropKey(&key);
        inv=EquipBag_GetInstance()+16;
        idx=ItemBag_FindByKey(inv,&key);
        if(idx==-1)return 0;
        if(!Inventory_SetSlotCountV3(inv,idx,*OV012C_S32PTR((self+ 36))))return 0;
        PlayRecord_ResetTrackerRange(*OV012C_S32PTR((self+ 36)));
    } else {
        char *profile=SaveMgr_GetActiveRecord(EquipBag_GetInstance())+ 44;
        int cost=*OV012C_S32PTR((self+ 36));
        if(*OV012C_S32PTR((profile+8))<cost)return 0;
        *OV012C_S32PTR((profile+8))-=cost;
        StageAudio_PlayCue(5,3,0,0,-1);
    }
    if(G8Inventory_AddItem(EquipBag_GetInstance()+16,self+ 20,0)==-1)return 0;
    return 1;
}
