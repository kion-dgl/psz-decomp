// FUN_overlay_4__0212b06c - readable. matched: src/ov004/FUN_overlay_4__0212b06c.c
/* Clear the target HUD text canvas and reset its populated flag. */
#define OV_SELF_0212B06C
#include "psz_ov004.h"

void FieldHud_TargetHudClearText(unsigned int *p) {if(p[0]){TextBoxCanvas_ClearSurface(OV_VPTR(p[0]),0);p[1]=0;}}
