// FUN_overlay_10__02120a74 - readable. matched: src/ov010/FUN_overlay_10__02120a74.c
/* Delete the last entered Friend Code digit, or cancel back to the main menu if empty. */
#define OV_SELF_02120A74
#define OV10_RETURN_MAIN_ARG
#include "psz_ov010.h"

int WifiMenu_FcInput_CancelOrBackspace(WifiMenuFcInput *fcInput, WifiMenuEvent *outEvent)
{
    if (fcInput->digitCount > 0) {
        fcInput->digits[--fcInput->digitCount] = -1;
        WifiMenu_FcInput_RedrawDigits(fcInput);
    } else {
        outEvent->type = 5;
        outEvent->kind = 0;
        WifiMenu_RequestReturnMain(0);
    }
    return 1;
}
