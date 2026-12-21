// FUN_overlay_12__021320d4 - readable. matched: src/ov012/FUN_overlay_12__021320d4.c
/* Look up the base icon index for an item key across weapon, armor, unit, and consumable tables. */
#define OV_SELF_021320D4
#include "psz_ov012_c.h"

int CityFacC_ShopItem_LookupBaseIcon(unsigned char *obj)
{
    switch (obj[0]) {
    case 0: {
        int pos_x = obj[1];
        unsigned valid = 0;
        do {
            if (pos_x < 0) break;
            if (pos_x >= 18) break;
            valid = 1;
        } while (0);
        if (valid)
            return g_CityFacC_ItemBaseIconTable[pos_x].a;
        break;
    }
    case 1: return 35;
    case 2: return 36;
    case 3: return obj[1] == 0 ? 38 : 39;
    case 4: return 40;
    }
    return -1;
}
