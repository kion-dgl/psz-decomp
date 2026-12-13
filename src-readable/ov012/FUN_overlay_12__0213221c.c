// FUN_overlay_12__0213221c - readable. matched: src/ov012/FUN_overlay_12__0213221c.c
/* Return the held stack count of a stackable item key in the player's inventory. */
#define OV_SELF_0213221C
#include "psz_ov012_c.h"

int CityFacC_ShopItem_GetInventoryQty(const void *item)
{
    if(ItemSlot_HasQuantity(item)) {
        void *inv=EquipBag_GetInstance()+16;
        int idx=ItemBag_FindByKey(inv,item);
        if(idx!=-1)return G8Item_GetMesetaValue(G8ActionMgr_LookupEntry(inv,idx));
    }
    return 0;
}
