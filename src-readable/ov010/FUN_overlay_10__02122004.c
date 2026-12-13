// FUN_overlay_10__02122004 - readable. matched: src/ov010/FUN_overlay_10__02122004.c
/* Allocate and construct the Friend Code numeric keypad screen. */
#define OV_SELF_02122004
#include "psz_ov010.h"

void *WifiMenu_CreateFriendCodeInput(unsigned int initParam)
{
    void *fcInput = psz_new(100);

    if (fcInput)
        return WifiMenu_FcInput_Ctor(fcInput, initParam);
    return fcInput;
}
