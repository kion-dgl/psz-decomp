// FUN_overlay_12__02134ca0 - readable. matched: src/ov012/FUN_overlay_12__02134ca0.c
/* Fill the shop list panel with generated stock items, affordability limits, and prices. */
#define OV_SELF_02134CA0
#include "psz_ov012_c.h"

int CityFacC_ShopBuy_PopulateList(void)
{
    int alt, currency, money, count, i, limit, afford, enabled, selected;
    Item item;
    int cur_cfg[6], *cur_row;
    if (CityFacC_ShopStock_PollState() == 2) {
        alt = CityFacC_ShopStock_GetShopKind() == 4;
        currency = CityFacC_ShopItem_GetPhotonDropCount();
        money = SaveMgr_GetActiveRecord(EquipBag_GetInstance())[13];
        count = CityFacC_ShopStock_GetStockCount();
        i = 0;
        if (count > 0) {
            for (; i < count; i++) {
                cur_row = CityFacC_ShopStock_GetStockEntry(i);
                item = *(Item *)cur_row;
                limit = 1;
                if (ItemSlot_HasQuantity(&item)) {
                    limit = ItemParam_GetMaxStackCount(&item);
                    limit -= CityFacC_ShopItem_GetInventoryQty(&item);
                    if (alt) afford = (int)FixedMath_Div(currency, cur_row[4]);
                    else afford = (int)FixedMath_Div(money, cur_row[4]);
                    if (afford <= limit) limit = afford;
                }
                enabled = 1;
                selected = 1;
                if (limit <= 0) { selected = 0; enabled = 0; }
                FbMem_ZeroBytes(cur_cfg, 24);
                cur_cfg[0] = i;
                cur_cfg[3] = selected;
                cur_cfg[2] = limit;
                cur_cfg[4] = enabled;
                cur_cfg[5] = cur_row[4];
                CityFacC_ShopList_AddEntryGlobal(cur_row, cur_cfg);
            }
        }
        return 1;
    }
    return 0;
}
