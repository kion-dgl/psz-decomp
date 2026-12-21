// FUN_overlay_10__02120bd0 - readable. matched: src/ov010/FUN_overlay_10__02120bd0.c
/* Clear and redraw all currently entered Friend Code digits as full-width numerals. */
#define OV_SELF_02120BD0
#include "psz_ov010.h"

void WifiMenu_FcInput_RedrawDigits(char *fcInput)
{
    unsigned short glyphStr[2];
    int idx;

    TextBoxCanvas_ClearSurface(fcInput + 12, 0);
    glyphStr[1] = 0;
    for (idx = 0; idx < 12; idx++) {
        int digit = OV_PTR(signed char *, fcInput)[88 + idx];
        if (digit != -1) {
            glyphStr[0] = digit + WIFI_FULLWIDTH_DIGIT_ZERO;
            TextLayer_DrawWideStr(fcInput + 12, glyphStr, 15 * idx + 8, 0, 2);
        }
    }
}
