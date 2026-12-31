// FUN_overlay_9__0211ff14 - readable. matched: src/ov009/FUN_overlay_9__0211ff14.c
/* Emit the lobby-start packet once while idle and advance the lobby-wait phase to 2. */
#include "psz_ov009.h"

int OptionMenu_LobbyWaitConfirmStart(unsigned int *menu, unsigned short *out_event)
{
    int dispatched = 0;

    if (menu[2] == 0) {
        out_event[0] = 10;
        out_event[1] = 4;
        OV_U32_AT(out_event, 4) = menu[1];
        dispatched = 1;
        menu[2] = 2;
    }
    return dispatched;
}
