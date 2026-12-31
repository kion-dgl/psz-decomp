// FUN_overlay_10__0211ff88 - readable. matched: src/ov010/FUN_overlay_10__0211ff88.c
/* Draw control text into the panel's body canvas, or clear the canvas when text is NULL. */
#define OV_SELF_0211FF88
#include "psz_ov010.h"

void WifiMenu_Panel_DrawBodyText(char *panel, const char *text, int posX, int posY)
{
    if (text)
        TextLayer_DrawControlStr(panel + 68, text, posX, posY, 2);
    else
        TextBoxCanvas_ClearSurface(panel + 68, 0);
}
