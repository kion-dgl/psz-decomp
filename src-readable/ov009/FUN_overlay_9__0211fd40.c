// FUN_overlay_9__0211fd40 - readable. matched: src/ov009/FUN_overlay_9__0211fd40.c
/* Emit the cancel event for the join-mode submenu and release sub-HUD ownership. */
#include "psz_ov009.h"

int OptionMenu_JoinModeCancel(unsigned int *menu, unsigned short *out_event)
{
    out_event[0] = 4;
    out_event[1] = 3;
    OV_U32_AT(out_event, 4) = 0;
    menu[4] = 0;
    return 1;
}
