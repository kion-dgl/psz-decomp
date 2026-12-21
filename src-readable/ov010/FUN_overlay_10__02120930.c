// FUN_overlay_10__02120930 - readable. matched: src/ov010/FUN_overlay_10__02120930.c
/* Handle confirming a keypad button or dismissing an error prompt on the Friend Code screen. */
#define OV_SELF_02120930
#include "psz_ov010.h"

int WifiMenu_FcInput_ConfirmKey(WifiMenuFcInput *fcInput, WifiMenuEvent *outEvent)
{
    int curX = fcInput->cursorX;
    int curY, keyCode, digitIdx, checkStatus;
    unsigned int friendKeyWords[2];

    if (curX < 0 || curX >= 3 || (curY = fcInput->cursorY) < 0 || curY >= 6)
        return 0;
    keyCode = g_WifiMenu_FcKeypadMap[curY][curX];
    switch (OV_U32(fcInput->phase)) {
    case 0:
        if (keyCode >= 0 && keyCode <= 9) {
            if (fcInput->digitCount >= 12)
                fcInput->digitCount = 11;
            digitIdx = fcInput->digitCount;
            if (digitIdx >= 0 && digitIdx < 12) {
                fcInput->digits[digitIdx] = keyCode;
                fcInput->digitCount++;
                WifiMenu_FcInput_RedrawDigits(fcInput);
            }
        } else if (keyCode == 10) {
            digitIdx = fcInput->digitCount;
            if (digitIdx > 0) {
                digitIdx--;
                fcInput->digitCount = digitIdx;
                fcInput->digits[digitIdx] = -1;
                WifiMenu_FcInput_RedrawDigits(fcInput);
            }
        } else if (keyCode == 11) {
            fcInput->digitCount = 0;
            WifiMenu_FcInput_ClearDigits(fcInput);
            WifiMenu_FcInput_RedrawDigits(fcInput);
        } else if (keyCode == 12) {
            friendKeyWords[0] = 0;
            friendKeyWords[1] = 0;
            checkStatus = WifiMenu_FcInput_ValidateCode(fcInput, friendKeyWords);
            if (checkStatus >= 0) {
                outEvent->type = 7;
                outEvent->kind = 5;
                outEvent->payload = checkStatus;
                WifiMenu_SetPendingFriendCode(friendKeyWords[0], friendKeyWords[1]);
            } else {
                switch (checkStatus) {
                case -2:
                    fcInput->phase = 2;
                    break;
                case -5:
                case -3:
                    fcInput->phase = 1;
                    break;
                case -4:
                    fcInput->phase = 3;
                    break;
                default:
                    fcInput->phase = 1;
                    break;
                }
                WifiMenu_FcInput_RefreshPrompt(fcInput);
            }
        } else if (keyCode == 13) {
            outEvent->type = 5;
            outEvent->kind = 0;
            WifiMenu_RequestReturnMain();
        }
        break;
    case 1:
    case 2:
        fcInput->phase = 0;
        WifiMenu_FcInput_RefreshPrompt(fcInput);
        break;
    case 3:
        outEvent->type = 5;
        outEvent->kind = 0;
        WifiMenu_RequestReturnMain();
        break;
    }
    return 1;
}
