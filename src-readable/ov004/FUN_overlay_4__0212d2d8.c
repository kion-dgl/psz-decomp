// FUN_overlay_4__0212d2d8 - readable. matched: src/ov004/FUN_overlay_4__0212d2d8.c
/* Draw the NPC tactics confirmation cursor and modal dialog frame. */
#define OV_SELF_0212D2D8
#include "psz_ov004.h"

void FieldHud_OptionMenuDrawConfirm(int *p)
{
    int y=p[19]*12;
    G9UiIcon_DrawAt(2, 167936, (y+306)<<12, p[0]);
    G9UiIcon_DrawAt(0, 163840, 1015808, p[0]);
}
