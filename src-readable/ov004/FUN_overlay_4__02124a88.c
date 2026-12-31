// FUN_overlay_4__02124a88 - readable. matched: src/ov004/FUN_overlay_4__02124a88.c
/* Return whether an equip slot index corresponds to one of the four armor unit slots. */
#define OV_SELF_02124A88
#include "psz_ov004.h"

int FieldHud_EquipMenuIsUnitSlot(void *self,int id){if(id>=2 && id<=5)return 1;return 0;}
