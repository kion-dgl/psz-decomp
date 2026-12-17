// FUN_overlay_12__0212a300 - readable. matched: src/ov012/FUN_overlay_12__0212a300.c
/* Validate a consumable/material item's param entry, stack count, and range. */
#define OV_SELF_0212A300
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacB_TradeItem_ValidateConsumable(int *item) {
    Header h1 = *OV_PTR(Header *, item);
    Header *ptr = &h1;
    if (ptr->b[3]) return 0;
    if (CombatItemDB_GetGeneralParam(ptr)) {
        if (G8Item_GetMesetaValue(item) <= 0) return 0;
        Header h2 = *OV_PTR(Header *, item);
        int flag = (h2.b[1] == 1);
        if (flag) {
            int val = (item[1] & 0x3fc000) >> 14;
            if (val < 1 || val > 15) return 0;
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
