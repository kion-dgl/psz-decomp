// FUN_overlay_9__0211f8ac - readable. matched: src/ov009/FUN_overlay_9__0211f8ac.c
/* Emit the transition event corresponding to the confirmed mode-select cursor index. */
#include "psz_ov009.h"

int OptionMenu_ModeSelectConfirm(unsigned int *menu, unsigned short *out_event)
{
    switch (menu[1]) {
    case 0:
        out_event[0] = 4;
        out_event[1] = 4;
        menu[4] = 0;
        break;
    case 1:
        out_event[0] = 7;
        out_event[1] = 8;
        break;
    case 2:
        out_event[0] = 11;
        out_event[1] = 1;
        break;
    }
    return 1;
}
