// FUN_overlay_12__02126c78 - readable. matched: src/ov012/FUN_overlay_12__02126c78.c
/* Check whether the player's bag contains at least one weapon eligible for synthesis. */
#define OV_SELF_02126C78
#include "psz_ov012_a.h"

int CityFacA_ElemSynthHasAnyWeapon(void *s) {
    char *bag = EquipBag_GetInstance() + 16;
    int i, count = OV012A_DEREF_S16(bag + 8);
    void *item;
    for (i = 0; i < count; i++) {
        item = G8ActionMgr_LookupEntry(bag, i);
        if (!EquipItem_IsEmpty(item) && CityFacA_ElemSynthIsWeaponValid(s, item)) return 1;
    }
    return 0;
}
