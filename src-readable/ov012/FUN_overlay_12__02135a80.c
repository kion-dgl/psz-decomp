// FUN_overlay_12__02135a80 - readable. matched: src/ov012/FUN_overlay_12__02135a80.c
/* Validate the selected inventory item for selling and open the sell confirmation dialog. */
#define OV_SELF_02135A80
#include "psz_ov012_c.h"

int CityFacC_ShopSell_OnSelectItem(Item16 *item, int index, int blocked)
{
    char *cur_self = CityFacC_ShopSell_GetGlobal();
    int amount, i, last, value, count;
    char cur_digits[8], text[9];
    const char *format;
    if (cur_self) {
        amount = 0;
        if (CityFacC_ShopSell_ValidateSale(item, index, blocked, &amount)) {
            *(Head4 *)(cur_self + 20) = item->head;
            *(Tail12 *)(cur_self + 24) = item->tail;
            *OV012C_S32PTR((cur_self + 36))= index;
            *OV012C_S32PTR((cur_self + 40))= amount;
            format = CityFacC_ShopMsg_LookupShopText(cur_self + 12, CityFacC_ShopUi_MapKindToMsgGroup(*OV012C_U32PTR(cur_self)), 0);
            value = amount;
            last = 0;
            count = 0;
            while (value > 0 && count < 8) {
                last = count;
                cur_digits[count] = (char)(value % 10 + 48);
                value /= 10;
                count++;
            }
            i = 0;
            while (last >= 0) text[i++] = cur_digits[last--];
            text[i] = 0;
            CityFacC_ShopUi_OpenDialog(OV012C_S32PTR((cur_self + 16)), format, (unsigned)text, 3,
                (unsigned)CityFacC_ShopSell_ConfirmDialog, (unsigned)CityFacC_ShopSell_CancelDialog, 0, 1);
            return 1;
        }
    }
    return 0;
}
