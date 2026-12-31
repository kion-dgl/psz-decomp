// FUN_overlay_12__02127948 - readable. matched: src/ov012/FUN_overlay_12__02127948.c
/* Return nonzero when an inventory item is non-empty and can be fortified. */
#define OV_SELF_02127948
#include "psz_ov012_a.h"

int CityFacA_FortifyIsWeaponValid(void *self, void *record) {if(EquipItem_IsEmpty(record))return 0;if(BattleItem_CanSpecialGrind(record))return 1;return 0;}
