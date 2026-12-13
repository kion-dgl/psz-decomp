// FUN_overlay_4__0212d0b4 - readable. matched: src/ov004/FUN_overlay_4__0212d0b4.c
/* Translate UI tactic selector index (0, 1, 2) to AI engine mode (2, 0, 1). */
#define OV_SELF_0212D0B4
#include "psz_ov004.h"

int FieldHud_OptionMenuMapTacticMode(void *p,int state) {switch(state){case 1:return 0;case 0:return 2;case 2:return 1;default:return 0;}}
