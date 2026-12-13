// FUN_overlay_9__02120110 - readable. matched: src/ov009/FUN_overlay_9__02120110.c
/* Return the expected controller action key for the lobby-wait menu's current role and phase. */
#define OV_SELF_02120110
#include "psz_ov009.h"

int OptionMenu_LobbyWaitGetExpectedKey(unsigned int *menu)
{
    int expected = 7;

    if (menu[2] != 1) {
        if (!menu[1])
            expected = 5;
        else
            expected = 6;
    }
    return expected;
}
