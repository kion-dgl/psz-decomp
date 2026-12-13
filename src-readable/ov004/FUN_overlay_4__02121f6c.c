// FUN_overlay_4__02121f6c - readable. matched: src/ov004/FUN_overlay_4__02121f6c.c
/* Clear the Mag menu text canvas and reset its populated flag. */
#define OV_SELF_02121F6C
#include "psz_ov004.h"

void FieldHud_MagMenuClearText(unsigned int *p) {if(p[27]){TextBoxCanvas_ClearSurface(OV_VPTR(p[27]),0);p[28]=0;}}
