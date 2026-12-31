// FUN_overlay_18__0211e7f0 - readable. matched: src/ov018/FUN_overlay_18__0211e7f0.c
/* Confirm customization when the cursor sits on the final proceed row. */
#define OV_SELF_0211E7F0
#include "psz_ov018.h"

int WirelessMenu_CustomizeOnConfirm(unsigned int *panel, unsigned short *out_event)
{
    if (panel[18] == 6) {
        out_event[0] = 5;
        out_event[1] = 2;
        return 1;
    }
    return 0;
}
