// FUN_overlay_12__0212bf68 - readable. matched: src/ov012/FUN_overlay_12__0212bf68.c
/* Validate and copy a partner-sent item record into a remote offer slot. */
#define OV_SELF_0212BF68
#include "psz_ov012_b.h"

int CityFacB_TradeOfferTable_SetRemoteSlot(Slot *self, int index, const Item *item) {
    Id first, second;
    if (index >= 0 && index <= 7 && CityFacB_TradeItem_IsTradeable(item)) {
        self[index].id = item->id;
        self[index].data = item->data;
        first = item->id;
        if (CombatItem_HasCategory(&first, 0)) {
            second = item->id;
            if (OV012B_EBOOL(second.b[1] == 17))
                self[index].data.a &= 0x01ffffff;
        }
        return 1;
    }
    return 0;
}
