// FUN_overlay_12__0213205c - readable. matched: src/ov012/FUN_overlay_12__0213205c.c
/* Resolve the 2D icon index and sprite bank for an item based on category and grind state. */
#define OV_SELF_0213205C
#include "psz_ov012_c.h"

int CityFacC_ShopItem_GetIconIndex(Item *item, int *bank)
{
    Key key = item->key;
    Key *kp = &key;
    if (BattleItem_IsGrindAtLimit(item) && ((int)(item->flags & 0x1000) >> 12)) {
        *bank = 1;
        switch (kp->bytes[0]) {
        case 0: {
            int sub = kp->bytes[1];
            unsigned int valid = 0;
            do {
                if (sub < 0) break;
                if (sub >= 18) break;
                valid = 1;
            } while (0);
            if (valid)
                return g_CityFacC_ItemGrindIconTable[sub * 2];
            break;
        }
        case 1:
            return 59;
        }
        return -1;
    }
    *bank = 0;
    return CityFacC_ShopItem_LookupBaseIcon(kp);
}
