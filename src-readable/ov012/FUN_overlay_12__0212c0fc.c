// FUN_overlay_12__0212c0fc - readable. matched: src/ov012/FUN_overlay_12__0212c0fc.c
/* Simulate adding partner offer items and Meseta to a copy of the player bag. */
#define OV_SELF_0212C0FC
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacB_TradeOfferTable_SimulateFit(unsigned char *self)
{
    int is_valid = 0;
    Inventory *source = CityFacB_TradeInv_GetPlayerBag();
    void *storage;
    int count;
    count = source->count;
    storage = psz_new_array(OV_UINT(count) << 4);
    if (storage) {
        Inventory *copy = OV_PTR(Inventory *, psz_new(12));
        if (copy) copy = SaveListView_Init3(copy, storage, OV_S16(count), OV_S16(count));
        if (copy) {
            is_valid = 1;
            ItemBag_ClearAllSlots(copy);
            for (int i = 0; i < count; i++) {
                void *item = G8ActionMgr_LookupEntry(source, i);
                if (!EquipItem_IsEmpty(item)) G8Inventory_AddItem(copy, item, 0);
            }
            for (int j = 0; j < 7; j++) {
                if (OV012B_EBOOL_NZ(EquipItem_IsEmpty(self + 20 * j) == 0)) {
                    if (!CityFacB_TradeItem_IsTradeable(self + 20 * j)) { is_valid = 0; break; }
                    if (G8Inventory_AddItem(copy, self + 20 * j, 0) == -1) { is_valid = 0; break; }
                }
            }
            if (is_valid) {
                unsigned char *owner = CityFacB_TradeInv_GetSaveRecord() + 44;
                int value = G8Item_GetMesetaValue(self + 140);
                int total = *OV_S32PTR((owner + 8)) + value;
                is_valid = total >= 0 && total <= 99999999;
            }
            if (copy) delete copy;
        }
        if (storage) psz_delete_buf(storage);
    }
    return is_valid;
}

#ifdef __cplusplus
}
#endif
