// FUN_overlay_4__0212331c - readable. matched: src/ov004/FUN_overlay_4__0212331c.c
/* Clear a 40-byte equip candidate entry and reset its member callbacks. */
#define OV_SELF_0212331C
#include "psz_ov004.h"

void FieldHud_EquipCandidateClear(unsigned int *p) {
    BattleItemEntry_Clear(p);
    p[4] = ~0u;
    *(FieldHudPair64 *)(p + 5) = g_FieldHud_StaticZeroPair64;
    *(FieldHudPair64 *)(p + 7) = g_FieldHud_StaticZeroPair64;
    p[9] = 0;
}
