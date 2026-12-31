// FUN_overlay_12__02126ea8 - readable. matched: src/ov012/FUN_overlay_12__02126ea8.c
/* Return nonzero when an inventory item is non-empty and accepts an element. */
#define OV_SELF_02126EA8
#include "psz_ov012_a.h"

int CityFacA_ElemSynthIsWeaponValid(void *unused, void *record) {if(EquipItem_IsEmpty(record))return 0;return BattleItem_CanSetElementLevel(record);}
