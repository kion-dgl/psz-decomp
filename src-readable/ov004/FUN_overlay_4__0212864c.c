// FUN_overlay_4__0212864c - readable. matched: src/ov004/FUN_overlay_4__0212864c.c
/* Draw vertically spaced technique row icons for the active category. */
#define OV_SELF_0212864C
#include "psz_ov004.h"

void FieldHud_TechMenuDrawRowIcons(int *p, int mode, char *records, int count, int x)
{
    int y, i;
    if (count>=0&&records) {
        y=0xf3000;
        if (mode==1)y=0x108000;
        for (i=0; i<count; i++) {
            G9UiIcon_DrawAt(OV_U16_AT(records, i*20), x, y, p[9]);
            y+=0xd000;
        }
    }
}
