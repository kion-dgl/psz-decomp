// FUN_overlay_12__0212a1a0 - readable. matched: src/ov012/FUN_overlay_12__0212a1a0.c
/* Validate a weapon item's attributes, element level, PA, and grind cap. */
#define OV_SELF_0212A1A0
#include "psz_ov012_b.h"

int CityFacB_TradeItem_ValidateWeapon(int *item) {
    Header head = *OV_PTR(Header *, item);
    signed char *def = CombatItemDB_GetWeaponGrindRec(&head);
    int i, val_cur, special, level, grind;

    if (def) {
        for (i = 1; i < 6; i++) {
            val_cur = 0;
            switch (i) {
            case 1: val_cur = (item[1] & 0x1fc0000) >> 18; break;
            case 2: val_cur = (item[1] & 0x3f800) >> 11; break;
            case 3: val_cur = (item[1] & 0x7f0) >> 4; break;
            case 4: val_cur = ((item[2] & OV_S32(0xfe000000)) >> 25) & 0x7f; break;
            case 5: val_cur = (item[2] & 0x1fc0000) >> 18; break;
            }
            if (val_cur < 0 || val_cur > 99) return 0;
        }
        special = (item[2] & 0x3e000) >> 13;
        if (special >= 21) return 0;
        if (special == 15 || special == 19) return 0;
        level = (item[2] & 0xe00) >> 9;
        if (level > 5) return 0;
        if (special && level == 0) return 0;
        if ((item[1] & 15) >= 4) return 0;
        grind = ((item[1] & OV_S32(0xfe000000)) >> 25) & 0x7f;
        if (def[4] < grind || grind > 99) return 0;
        if ((*OV_U32PTR(def) >> 18)) return 1;
        return 0;
    }
    return 0;
}
