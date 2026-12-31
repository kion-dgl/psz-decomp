// FUN_overlay_12__02134d70 - readable. matched: src/ov012/FUN_overlay_12__02134d70.c
/* Validate inventory/funds for a selected purchase and open the buy confirmation dialog. */
#define OV_SELF_02134D70
#include "psz_ov012_c.h"

int CityFacC_ShopBuy_OnSelectItem(const unsigned *item, int index)
{
    int *cur_self = CityFacC_ShopBuy_GetGlobal();
    int price, category, style, i, last, value, result;
    signed char reverse[8];
    char cur_digits[9];
    const char *format;
    if (cur_self) {
        price = 0;
        if (CityFacC_ShopBuy_ValidatePurchase(item, index, &price)) {
            *(Key *)(cur_self + 5) = *(const Key *)item;
            *(Tail *)(cur_self + 6) = *(const Tail *)(item + 1);
            cur_self[9] = price;
            category = CityFacC_ShopUi_MapKindToMsgGroup(cur_self[0]);
            style = 0;
            if (CityFacC_ShopItem_IsTechLearned(item, (int)(item[1] & 0x3fc000) >> 14)) style = 3;
            else if (!CityFacC_ShopItem_CheckEquipReq(item)) style = 1;
            else if (!CityFacC_ShopInfoWin_CanEquipItem(item)) style = 2;
            format = CityFacC_ShopMsg_LookupShopText(cur_self + 3, category, style);
            value = price;
            last = 0;
            for (i = 0; value > 0 && i < 8; i++) {
                last = i;
                reverse[i] = (value % 10) + '0';
                value /= 10;
            }
            i = 0;
            while (last >= 0) cur_digits[i++] = reverse[last--];
            cur_digits[i] = 0;
            result = (((CityFacC_ShopStock_GetShopKind() == 4) ? E1 : E0) != 0) ? 0 : 1;
            CityFacC_ShopUi_OpenDialog(cur_self + 4, format, cur_digits, 3, CityFacC_ShopBuy_ConfirmPurchase, CityFacC_ShopBuy_CancelDialog, 0, result);
            return 1;
        }
    }
    return 0;
}
