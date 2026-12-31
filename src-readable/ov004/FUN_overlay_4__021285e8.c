// FUN_overlay_4__021285e8 - readable. matched: src/ov004/FUN_overlay_4__021285e8.c
/* Draw the technique menu selection cursor according to current mode and row index. */
#define OV_SELF_021285E8
#include "psz_ov004.h"

void FieldHud_TechMenuDrawCursor(int *p)
{
    if (p[2]==1)G9UiIcon_DrawAt(0, 20480, p[4]*53248+987136, p[9]);
    else G9UiIcon_DrawAt(2, 16384, 1044480, p[9]);
}
