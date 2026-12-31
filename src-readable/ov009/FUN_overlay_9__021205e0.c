// FUN_overlay_9__021205e0 - readable. matched: src/ov009/FUN_overlay_9__021205e0.c
/* Handle filter-menu cancel: emit back event during selection or cancel an active search. */
#include "psz_ov009.h"

int OptionMenu_FilterMenuCancel(int *menu, short *out_event)
{
    if (menu[30] == 0) {
        out_event[0] = 5;
        out_event[1] = 3;
        OV_U32_AT(out_event, 4) = 1;
        return 1;
    }
    if (menu[30] == 1) {
        OptionMenu_FilterMenuSetPhase(menu, 0);
        return 1;
    }
    return 0;
}
