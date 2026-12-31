// FUN_overlay_12__02134514 - readable. matched: src/ov012/FUN_overlay_12__02134514.c
/* Look up an item's base price table entry and apply weapon/armor modifier multipliers. */
#define OV_SELF_02134514
#include "psz_ov012_c.h"

int CityFacC_ShopStock_CalcItemPrice(void *obj, void *item)
{
    int out_status = 0;
    short *category = CityFacC_ShopStock_FindPriceCategory(obj, item);
    int *cur_entry = CityFacC_ShopStock_FindPriceEntry(category, item);
    if (cur_entry[1] > 0)
        out_status = cur_entry[1];
    else if (cur_entry[1] == 0) {
        int value = CityFacC_ShopStock_ApplyPriceModifiers(item, cur_entry[0]);
        out_status = (value * category[1]) / 100;
    }
    return out_status;
}
