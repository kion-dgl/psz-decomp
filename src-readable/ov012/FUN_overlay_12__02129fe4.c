// FUN_overlay_12__02129fe4 - readable. matched: src/ov012/FUN_overlay_12__02129fe4.c
/* Validate whether an item record is legally tradeable across all categories. */
#define OV_SELF_02129FE4
#include "psz_ov012_b.h"

int CityFacB_TradeItem_IsTradeable(const unsigned int *item)
{
    Head4 header, copy;
    unsigned char *gfx_handle;
    int value;
    header = *OV_PTR(const Head4 *, item);
    gfx_handle = header.b;
    switch (header.b[0]) {
    case 0:
        if (gfx_handle[1] == 17) return CityFacB_TradeItem_ValidateMag(item);
        return CityFacB_TradeItem_ValidateWeapon(item);
    case 1:
        return CityFacB_TradeItem_ValidateArmor(item);
    case 2:
        if (gfx_handle[3]) return 0;
        return ItemDB_LookupUnitBonus(gfx_handle) != 0;
    case 3:
        return CityFacB_TradeItem_ValidateConsumable(item);
    case 4:
        value = G8Item_GetMesetaValue(item);
        return value >= 0 && value <= 99999999;
    default:
        {
            unsigned sum = 0, packed, all_ff;
            int i;
            for (i = 0; i < 3; i++) sum += item[i + 1];
            copy = *OV_PTR(const Head4 *, item);
            packed = (OV_UINT(copy.b[0]) << 24) | (OV_UINT(copy.b[1]) << 16) | (OV_UINT(copy.b[2]) << 8) | copy.b[3];
            all_ff = (packed == ~0u);
            return all_ff && sum == 0;
        }
    }
}
