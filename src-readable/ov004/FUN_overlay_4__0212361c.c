// FUN_overlay_4__0212361c - readable. matched: src/ov004/FUN_overlay_4__0212361c.c
/* Wait for fade completion and reset equip menu state and resource flags. */
#define OV_SELF_0212361C
#include "psz_ov004.h"

void FieldHud_EquipMenuWaitFade(int *p) {if(!ScreenFade_IsAnyActive()) {p[55]=0;p[58]=0;p[59]=-1;p[52]=1;}}
