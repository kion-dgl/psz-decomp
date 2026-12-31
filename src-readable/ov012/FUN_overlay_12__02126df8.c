// FUN_overlay_12__02126df8 - readable. matched: src/ov012/FUN_overlay_12__02126df8.c
/* Consume the selected Element item and imbue the target weapon with its element. */
#define OV_SELF_02126DF8
#include "psz_ov012_a.h"

int CityFacA_ElemSynthApply(int *self){
    void *inventory,*material,*target;
    int effect;
    if(self[5]<0 || self[4]<0)return 0;
    inventory=EquipBag_GetInstance()+16;
    material=ItemBag_GetSlot(inventory,self[5]);
    target=ItemBag_GetSlot(inventory,self[4]);
    if(!material)return 0;
    if(!CityFacA_ItemCat_MapSubtypeIndex(material))return 0;
    if(!ItemSlot_HasQuantity(material))return 0;
    if(!ItemBag_TryEquipSlot(inventory,self[5],0,1))return 0;
    effect=CityFacA_ItemCat_MapSubtypeIndex(material);
    if(!target)return 0;
    if(!CityFacA_ElemSynthIsWeaponValid(self,target))return 0;
    if(!CityFacA_ElemSynthRollElementLevel(self,target,effect))return 0;
    if(Inventory_SetSlotCountV3(inventory,self[5],1))return 1;
    return 0;
}
