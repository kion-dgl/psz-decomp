// FUN_overlay_10__02120bbc - readable. matched: src/ov010/FUN_overlay_10__02120bbc.c
/* Reset all 12 Friend Code digit slots to the empty sentinel (-1). */
#define OV_SELF_02120BBC
#include "psz_ov010.h"

void *WifiMenu_FcInput_ClearDigits(WifiMenuFcInput *fcInput)
{
    int idx;

    for (idx = 0; idx < 12; idx++)
        fcInput->digits[idx] = -1;
    return fcInput;
}
