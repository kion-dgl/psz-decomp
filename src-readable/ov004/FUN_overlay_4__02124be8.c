// FUN_overlay_4__02124be8 - readable. matched: src/ov004/FUN_overlay_4__02124be8.c
/* Clear a 20-byte inventory menu entry and reset its bag slot index to -1. */
#define OV_SELF_02124BE8
#include "psz_ov004.h"

void FieldHud_ItemEntryClear(int *p){BattleItemEntry_Clear(p);p[4]=-1;}
