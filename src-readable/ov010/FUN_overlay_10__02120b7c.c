// FUN_overlay_10__02120b7c - readable. matched: src/ov010/FUN_overlay_10__02120b7c.c
/* Convert 12 entered digits to ASCII, parse the 64-bit DWC friend key, and validate registration. */
#define OV_SELF_02120B7C
#include "psz_ov010.h"

int WifiMenu_FcInput_ValidateCode(WifiMenuFcInput *fcInput, unsigned long long *outFriendKey)
{
    char digitStr[13];
    int idx;

    if (fcInput->digitCount == 12) {
        digitStr[12] = 0;
        for (idx = 0; idx < 12; idx++)
            digitStr[idx] = fcInput->digits[idx] + 48;
        *outFriendKey = G10_DwcStringToFriendKey(digitStr);
        return FriendList_RegisterByText(digitStr, 0);
    }
    return -3;
}
