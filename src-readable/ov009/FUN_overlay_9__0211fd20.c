// FUN_overlay_9__0211fd20 - readable. matched: src/ov009/FUN_overlay_9__0211fd20.c
/* Emit the transition event corresponding to the confirmed join-mode selection. */
#include "psz_ov009.h"

int OptionMenu_JoinModeConfirm(unsigned int *menu, unsigned short *out_event)
{
    switch (menu[1]) {
    case 0:
        out_event[0] = 7;
        out_event[1] = 5;
        break;
    case 1:
        out_event[0] = 11;
        out_event[1] = 11;
        break;
    }
    return 1;
}
