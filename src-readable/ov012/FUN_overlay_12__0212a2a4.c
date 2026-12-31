// FUN_overlay_12__0212a2a4 - readable. matched: src/ov012/FUN_overlay_12__0212a2a4.c
/* Validate an armor item's slot count and grind level against its table cap. */
#define OV_SELF_0212A2A4
#include "psz_ov012_b.h"

int CityFacB_TradeItem_ValidateArmor(int *ctx) {
    Key_0212a2a4 key;
    signed char *entry;
    int word, value;
    key = *OV_PTR(Key_0212a2a4 *, ctx);
    entry = CombatItemDB_GetArmorGrindRec(&key);
    if (entry) {
        word = ctx[1];
        if (((word & (7 << 22)) >> 22) > 4) return 0;
        value = ((word & OV_S32(0xfe000000)) >> 25) & 0x7f;
        if (entry[9] < value || value > 99) return 0;
        return 1;
    }
    return 0;
}
