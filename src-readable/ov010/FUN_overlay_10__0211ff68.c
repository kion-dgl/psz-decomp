// FUN_overlay_10__0211ff68 - readable. matched: src/ov010/FUN_overlay_10__0211ff68.c
/* Draw control text into the panel's title canvas, or clear the canvas when text is NULL. */
#define OV_SELF_0211FF68
#include "psz_ov010.h"

void WifiMenu_Panel_DrawTitleText(char *panel, const char *text, int posX, int posY)
{
    if (text)
        TextLayer_DrawControlStr(panel + 8, text, posX, posY, 2);
    else
        TextBoxCanvas_ClearSurface(panel + 8, 0);
}
