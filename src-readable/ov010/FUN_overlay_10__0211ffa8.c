// FUN_overlay_10__0211ffa8 - readable. matched: src/ov010/FUN_overlay_10__0211ffa8.c
/* Draw vertically centered multi-line control text into the panel's body canvas. */
#define OV_SELF_0211FFA8
#include "psz_ov010.h"

void WifiMenu_Panel_DrawCenteredBody(char *panel, void *text, int alignShift)
{
    if (text) {
        int lineCount = TextLayout_CountLines(text);
        int posY = OV_S32_AT(panel, 140) - lineCount * 10;
        posY >>= alignShift + 1;
        TextLayer_DrawControlStr(panel + 68, text, 100, posY, 2);
    } else
        TextBoxCanvas_ClearSurface(panel + 68, 0);
}
