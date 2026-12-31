// FUN_overlay_4__02123348 - readable. matched: src/ov004/FUN_overlay_4__02123348.c
/* Clear a 28-byte equipped slot record and mark its slot index invalid. */
#define OV_SELF_02123348
#include "psz_ov004.h"

void FieldHud_EquipSlotClear(unsigned int *p) {BattleItemEntry_Clear(p);p[4]=0;p[5]=~0U;p[6]=0;}
