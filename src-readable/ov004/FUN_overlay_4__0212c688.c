// FUN_overlay_4__0212c688 - readable. matched: src/ov004/FUN_overlay_4__0212c688.c
/* Clear the party menu text canvas and reset its populated state word. */
#define OV_SELF_0212C688
#include "psz_ov004.h"

void FieldHud_PartyMenuClearText(unsigned int *p) {if(p[0])TextBoxCanvas_ClearSurface(OV_VPTR(p[0]),0);p[8]=0;}
