// FUN_overlay_4__0212825c - readable. matched: src/ov004/FUN_overlay_4__0212825c.c
/* Return whether a technique menu state index is within the valid range 0..5. */
#define OV_SELF_0212825C
#include "psz_ov004.h"

int FieldHud_TechMenuIsValidState(void *p,int index) {if(index<0 || index>=6)return 0;return 1;}
