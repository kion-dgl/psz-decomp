// FUN_overlay_4__02126554 - readable. matched: src/ov004/FUN_overlay_4__02126554.c
/* Draw the inventory action popup cursor in submenu states 7 and 9. */
#define OV_SELF_02126554
#include "psz_ov004.h"

void FieldHud_ItemMenuDrawActionCursor(int *p) {
    int t[4];
    vec16_zero(t);
    switch (p[0]) {
    case 7:
        if (p[29] >= 0) {
            OV_S16_AT(t, 0) = 4;
            t[2] = 0xad000;
            t[3] = (p[29] * 13 + 250) << 12;
            SubHudSprite_Submit(t, p[37]);
        }
        break;
    case 9:
        OV_S16_AT(t, 0) = 5;
        t[2] = 0xad000;
        t[3] = 0xfa000;
        SubHudSprite_Submit(t, p[37]);
        break;
    }
}
