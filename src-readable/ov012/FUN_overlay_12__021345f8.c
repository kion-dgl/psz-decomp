// FUN_overlay_12__021345f8 - readable. matched: src/ov012/FUN_overlay_12__021345f8.c
/* Scale an item's base price by weapon/armor grind, element, slot, and photon modifiers. */
#define OV_SELF_021345F8
#include "psz_ov012_c.h"

int CityFacC_ShopStock_ApplyPriceModifiers(const int *item, int base)
{
    int cur_factor;
    Table5 levels;
    Desc cat, sub, desc;
    if (base < 0) base = 0;
    cur_factor = 0;
    desc = *(const Desc *)item;
    cat = desc;
    switch (cat.a) {
    case 0:
        cur_factor += CityFacC_ShopStock_ClampPercentA(((item[1] & (int)0xfe000000) >> 25) & 0x7f);
        {
            int item_val = (item[2] & (0x3e << 12)) >> 13;
            cur_factor += (item_val >= 1 && item_val < 21) ? 50 : 0;
        }
        cur_factor += CityFacC_ShopStock_ClampPercentB(Weapon_GetElementAdjust(item, 1));
        cur_factor += CityFacC_ShopStock_ClampPercentB(Weapon_GetElementAdjust(item, 2));
        cur_factor += CityFacC_ShopStock_ClampPercentB(Weapon_GetElementAdjust(item, 3));
        cur_factor += CityFacC_ShopStock_ClampPercentB(Weapon_GetElementAdjust(item, 4));
        cur_factor += CityFacC_ShopStock_ClampPercentB(Weapon_GetElementAdjust(item, 5));
        break;
    case 1:
        cur_factor += CityFacC_ShopStock_ClampPercentA(((item[1] & (int)0xfe000000) >> 25) & 0x7f);
        {
            int item_val = (item[1] & (7 << 22)) >> 22;
            if (item_val <= 4) {
                levels = g_CityFacC_PriceModFactorTable;
                item_val = levels.v[item_val];
            } else
                item_val = 0;
            cur_factor += item_val;
        }
        break;
    case 3:
        sub = desc;
        if (sub.b == 1) {
            int item_val = (item[1] & (0xff << 14)) >> 14;
            cur_factor += (item_val > 0 && item_val <= 15) ? (item_val - 1) * 100 : 0;
        }
        break;
    }
    if (cur_factor) {
        unsigned long long b64 = (unsigned long long)(long long)base;
        unsigned long long adj = b64 + (b64 * (unsigned int)cur_factor) / 100ULL;
        if (adj > 99999999ULL) adj = 99999999ULL;
        base = (int)adj;
    }
    return base;
}
