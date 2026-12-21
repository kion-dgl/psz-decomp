// FUN_overlay_12__021287a8 - readable. matched: src/ov012/FUN_overlay_12__021287a8.c
/* Transfer an item stack between player inventory and personal/shared storage. */
#define OV_SELF_021287A8
#include "psz_ov012_b.h"

int CityFacB_StorageItemPanel_TransferItem(int *self, void *item, int slot)
{
    void *pack,*store;
    if(self[1]==0) {
        pack=EquipBag_GetInstance()+ 16;
        if(self[2]==0)store=EquipBag_GetInstance()+ 40;
        else store=EquipBag_GetInstance()+ 28;
        if(!ItemBag_HasEquippedItem(store,item) || !ItemBag_TryEquipSlot(pack,slot,1,G8Item_GetMesetaValue(item)))return 0;
        if(G8Inventory_AddItem(store,item,1)==-1)return 0;
        if(!Inventory_SetSlotCountV3(pack,slot,G8Item_GetMesetaValue(item)))return 0;
        self[12]=1;return 1;
    } else {
        pack=EquipBag_GetInstance()+ 16;
        if(self[2]==0)store=EquipBag_GetInstance()+ 40;
        else store=EquipBag_GetInstance()+ 28;
        if(!ItemBag_HasItem(pack,item) || !ItemBag_TryEquipSlot(store,slot,1,G8Item_GetMesetaValue(item)))return 0;
        if(G8Inventory_AddItem(pack,item,0)==-1)return 0;
        if(!Inventory_SetSlotCountV3(store,slot,G8Item_GetMesetaValue(item)))return 0;
        self[12]=1;return 1;
    }
}
