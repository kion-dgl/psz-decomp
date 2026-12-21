// FUN_overlay_10__02121d64 - readable. matched: src/ov010/FUN_overlay_10__02121d64.c
/* Format a 12-digit Friend Code string into wide characters grouped in 4s with full-width spaces. */
#define OV_SELF_02121D64
#include "psz_ov010.h"

void WifiMenu_InfoCard_FormatCode(void *card, unsigned short *outWide, const signed char *inDigits)
{
    int outLen = 0;
    int idx;

    for (idx = 0; idx < 13; idx++) {
        if (idx % 4 == 0) {
            outWide[outLen] = 0x3000;
            outLen++;
        }
        outWide[outLen] = inDigits[idx];
        outLen++;
    }
}
