// FUN_overlay_12__0212bf0c - readable. matched: src/ov012/FUN_overlay_12__0212bf0c.c
/* Adjust the stack quantity of a staged trade slot, clearing if zero. */
#define OV_SELF_0212BF0C
#include "psz_ov012_b.h"

#ifdef __cplusplus
extern "C" {
#endif

int CityFacB_TradeOfferTable_SetSlotCount(struct Item_0212bf0c *ctx, int index, int count) {
    if (count >= 0 && index >= 0 && index < 8) {
        struct Item_0212bf0c *target = &ctx[index];
        if (OV012B_BOOL_NZ(EquipItem_IsEmpty(target) == 0) && ItemSlot_HasQuantity(target)) {
            if (count == 0 && index != 7) {
                target->f[4] = -1;
                BattleItemEntry_Clear(target);
            } else
                G10_ItemSetStackCount(target, count);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
