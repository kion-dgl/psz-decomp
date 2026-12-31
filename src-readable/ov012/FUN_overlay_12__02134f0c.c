// FUN_overlay_12__02134f0c - readable. matched: src/ov012/FUN_overlay_12__02134f0c.c
/* Verify stock bounds, inventory capacity, and Meseta/Photon Drop funds for a purchase. */
#define OV_SELF_02134F0C
#include "psz_ov012_c.h"

int CityFacC_ShopBuy_ValidatePurchase(void *item, int index, int *cost)
{
    int cur_total;
    int cur_count = CityFacC_ShopStock_GetStockCount();
    int *cur_record;
    if (index < 0 || cur_count <= index) return 0;
    cur_record = CityFacC_ShopStock_GetStockEntry(index);
    cur_total = (int)((unsigned int)cur_record[4] * (unsigned int)G8Item_GetMesetaValue(item));
    *cost = cur_total;
    if (((CityFacC_ShopStock_GetShopKind() == 4) ? E1 : E0)) {
        int balance = CityFacC_ShopItem_GetPhotonDropCount();
        if (cur_total <= 0 || balance < cur_total) return 0;
    } else {
        char *player = SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 44;
        if (cur_total <= 0 || *OV012C_S32PTR((player + 8))< cur_total) return 0;
    }
    if (!ItemBag_HasItem(EquipBag_GetInstance() + 16, item)) return 0;
    return 1;
}
