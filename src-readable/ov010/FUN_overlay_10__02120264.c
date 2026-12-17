// FUN_overlay_10__02120264 - readable. matched: src/ov010/FUN_overlay_10__02120264.c
/* Clear and replace the status panel's title text when a non-null string is supplied. */
#define OV_SELF_02120264
#include "psz_ov010.h"

void WifiMenu_StatusPanel_SetTitle(void *panel, const char *titleText)
{
    if (titleText) {
        WifiMenu_Panel_DrawTitleText(panel, 0, 0, 0);
        WifiMenu_Panel_DrawTitleText(panel, titleText, 0, 0);
    }
}
