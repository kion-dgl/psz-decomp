// FUN_overlay_4__02124a64 - readable. matched: src/ov004/FUN_overlay_4__02124a64.c
/* Commit any pending equip slot selection index and clear both pending fields. */
#define OV_SELF_02124A64
#include "psz_ov004.h"

void FieldHud_EquipMenuApplyPendingSel(int *p) {int value=p[60];if(value<0)value=0;p[58]=value;p[59]=-1;p[60]=-1;}
