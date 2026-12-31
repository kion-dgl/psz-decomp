// FUN_overlay_10__02121060 - readable. matched: src/ov010/FUN_overlay_10__02121060.c
/* Store the two 32-bit halves of a validated 64-bit Friend Code pending nickname entry. */
#define OV_SELF_02121060
#include "psz_ov010.h"

void WifiMenu_SetPendingFriendCode(unsigned int lowWord, unsigned int highWord)
{
    unsigned int *ctrlWords = OV_PTR(unsigned int *, &g_WifiMenu_Controller);

    ctrlWords[11] = lowWord;
    ctrlWords[12] = highWord;
}
