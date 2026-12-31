// FUN_overlay_9__0211f8e0 - readable. matched: src/ov009/FUN_overlay_9__0211f8e0.c
/* Emit the cancel event for the mode-select submenu. */
#include "psz_ov009.h"

int OptionMenu_ModeSelectCancel(void *menu, unsigned short *out_event)
{
    out_event[0] = 7;
    out_event[1] = 0;
    OV_U32_AT(out_event, 4) = 8;
    return 1;
}
