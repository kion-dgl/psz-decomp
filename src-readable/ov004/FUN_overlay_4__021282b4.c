// FUN_overlay_4__021282b4 - readable. matched: src/ov004/FUN_overlay_4__021282b4.c
/* Advance the technique menu to state 2 once screen fade completes. */
#define OV_SELF_021282B4
#include "psz_ov004.h"

void FieldHud_TechMenuWaitFade(void *p) {if(!ScreenFade_IsAnyActive())FieldHud_TechMenuSetState(p,1);}
