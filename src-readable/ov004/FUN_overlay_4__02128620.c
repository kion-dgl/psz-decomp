// FUN_overlay_4__02128620 - readable. matched: src/ov004/FUN_overlay_4__02128620.c
/* Draw the technique category banner sprite unless on the root category screen. */
#define OV_SELF_02128620
#include "psz_ov004.h"

void FieldHud_TechMenuDrawCategoryHeader(int *p) {if(p[2]!=1)G9UiIcon_DrawAt(0,20480,p[5]*53248+1073152,p[9]);}
