// FUN_overlay_10__0211f2b4 - readable. matched: src/ov010/FUN_overlay_10__0211f2b4.c
/* Toggle between the two software-keyboard character pages and animate the page arrow. */
#define OV_SELF_0211F2B4
#include "psz_ov010.h"

int WifiMenu_Kb_SwitchPage(char *kb, int forward)
{
    int prevCharset, nextCharset;

    if (OV_U32_AT(kb, 0) == 3)
        return 0;
    prevCharset = WifiMenu_Kb_GetCurrentCharsetId(kb);
    OV_S32_AT(kb, 152) = OV_S32(OV_U32_AT(kb, 152) + 1) % 2;
    nextCharset = WifiMenu_Kb_GetCurrentCharsetId(kb);
    WifiMenu_Kb_ReloadPageSprite(kb, prevCharset, nextCharset);
    if (WifiMenu_Kb_GetSelectedKeyCode(kb) == 65535)
        WifiMenu_Kb_MoveCursor(kb, 0);
    OV_S16_AT(kb, 252) = forward ? 2 : -2;
    OV_U32_AT(kb, 164) = 0;
    return 1;
}
