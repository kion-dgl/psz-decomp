// FUN_overlay_4__0212512c - readable. matched: src/ov004/FUN_overlay_4__0212512c.c
/* Reset the inventory submenu selection to -1 and set the new menu state. */
#define OV_SELF_0212512C
#include "psz_ov004.h"

void FieldHud_ItemMenuSetState(unsigned int *self,unsigned int state){self[29]=~0u;self[0]=state;}
