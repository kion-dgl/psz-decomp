// FUN_overlay_4__0212b664 - readable. matched: src/ov004/FUN_overlay_4__0212b664.c
/* Look up an item's 1..7 star rarity tier from the weapon, armor, unit, or item DB. */
#define OV_SELF_0212B664
#include "psz_ov004.h"

int FieldHud_TargetHudGetItemRarity(void *unused, const unsigned char *item) {
    FieldHudKey4 a, b, c, d;
    int result = 0;
    switch (item[0]) {
    case 0:
        if (item[1] == 17) break;
        a = *(const FieldHudKey4 *)item;
        {
            char *p = CombatItemDB_GetWeaponGrindRec(&a);
            if (p) result = ((int)OV_U16_AT(p, 10) >> 11) + 1;
        }
        break;
    case 1:
        b = *(const FieldHudKey4 *)item;
        {
            FieldHudRank16 *p = CombatItemDB_GetArmorGrindRec(&b);
            if (p) result = p->rank + 1;
        }
        break;
    case 2:
        c = *(const FieldHudKey4 *)item;
        {
            FieldHudRank8 *p = ItemDB_LookupUnitBonus(&c);
            if (p) result = p->rank + 1;
        }
        break;
    case 3:
        d = *(const FieldHudKey4 *)item;
        {
            FieldHudRank16 *p = CombatItemDB_GetGeneralParam(&d);
            if (p) result = p->rank + 1;
        }
        break;
    }
    return result;
}
