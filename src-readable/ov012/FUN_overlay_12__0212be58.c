// FUN_overlay_12__0212be58 - readable. matched: src/ov012/FUN_overlay_12__0212be58.c
/* Verify a staged item or Meseta amount against the local player's inventory. */
#define OV_SELF_0212BE58
#include "psz_ov012_b.h"

int CityFacB_TradeOfferTable_ValidateSlot(void *self, int slot, int index, void *item) {
    /* note: declaration order preserved for stack layout */
    void *found;
    int quantity;
    int stackable;
    int valid;
    if (slot != 7) {
        found = G8ActionMgr_LookupEntry(CityFacB_TradeInv_GetPlayerBag(), index);
        if (EquipItem_IsEmpty(found))
            return 0;
        quantity = G8Item_GetMesetaValue(item);
        stackable = ItemSlot_HasQuantity(found);
        if (quantity >= 0 && quantity <= G8Item_GetMesetaValue(found))
            valid = 1;
        else
            valid = 0;
        if (!CityFacB_TradeOfferTable_GetSlot(self, CityFacB_TradeOfferTable_FindByBagIdx(self, index))) {
            if (!stackable || valid)
                return 1;
            return 0;
        }
    }
    return 0;
}
