// FUN_overlay_12__02135b54 - readable. matched: src/ov012/FUN_overlay_12__02135b54.c
/* Check whether an inventory slot can be sold and compute total Meseta proceeds. */
#define OV_SELF_02135B54
#include "psz_ov012_c.h"

int CityFacC_ShopSell_ValidateSale(void *item, int index, int blocked, int *amount)
{
    int price, total, balance, next;
    char *rec, *manager;
    if (blocked) return 0;
    price = CityFacC_ShopStock_GetSellPriceGlobal(item);
    total = price * G8Item_GetMesetaValue(item);
    if (total <= 0) return 0;
    *amount = total;
    rec = SaveMgr_GetActiveRecord(EquipBag_GetInstance()) + 44;
    balance = *OV012C_S32PTR((rec + 8));
    next = balance + total;
    if (next < balance || next > 99999999) return 0;
    manager = EquipBag_GetInstance();
    if (ItemBag_TryEquipSlot(manager + 16, index, 1, G8Item_GetMesetaValue(item))) return 1;
    return 0;
}
