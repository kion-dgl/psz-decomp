// FUN_overlay_12__021278ac - readable. matched: src/ov012/FUN_overlay_12__021278ac.c
/* Boost the selected weapon attribute percentage and record the resulting delta. */
#define OV_SELF_021278AC
#include "psz_ov012_a.h"

int CityFacA_FortifyApply(int *self) {
    void *item;
    char *mgr;
    int stat;
    if (self[6] < 0 || self[5] < 0) return 0;
    mgr = EquipBag_GetInstance();
    item = ItemBag_GetSlot(mgr + 16, self[5]);
    switch (self[6]) {
    case 0: stat = 1; break;
    case 1: stat = 2; break;
    case 2: stat = 3; break;
    case 3: stat = 4; break;
    default: stat = 0; break;
    }
    if (!item) return 0;
    if (!CityFacA_FortifyIsWeaponValid(self, item)) return 0;
    if (!stat) return 0;
    self[7] = Weapon_GetElementAdjust(item, stat);
    if (!WeaponItem_BoostElementPctV5(item, stat, -1)) return 0;
    self[8] = Weapon_GetElementAdjust(item, stat);
    return 1;
}
