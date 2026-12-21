// FUN_overlay_4__02129b6c - readable. matched: src/ov004/FUN_overlay_4__02129b6c.c
/* Return whether a status badge slot index is outside the valid 0..5 range. */
#define OV_SELF_02129B6C
#include "psz_ov004.h"

int FieldHud_BadgeIsSlotInvalid(void *p,int index) {if(index<0 || index>=6)return 1;return 0;}
