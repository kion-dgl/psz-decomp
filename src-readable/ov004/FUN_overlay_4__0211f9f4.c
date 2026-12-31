// FUN_overlay_4__0211f9f4 - readable. matched: src/ov004/FUN_overlay_4__0211f9f4.c
/* Draw the action palette ready indicator at its fixed sub-screen coordinates. */
#define OV_SELF_0211F9F4
#include "psz_ov004.h"

void FieldHud_PaletteDrawMarker(int *p)
{
    if (p[12]&2) {
        int d[4];
        vec16_zero(d);
        OV_S16_AT(d, 0)=0;
        d[2]=20480;
        d[3]=806912;
        SubHudSprite_Submit(d, p[0]);
    }
}
