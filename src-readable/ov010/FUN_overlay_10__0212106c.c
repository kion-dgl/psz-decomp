// FUN_overlay_10__0212106c - readable. matched: src/ov010/FUN_overlay_10__0212106c.c
/* Return the 64-bit Friend Code saved during numeric keypad validation. */
#define OV_SELF_0212106C
#include "psz_ov010.h"

unsigned long long WifiMenu_GetPendingFriendCode(void)
{
    return g_WifiMenu_Controller.pendingFriendCode;
}
