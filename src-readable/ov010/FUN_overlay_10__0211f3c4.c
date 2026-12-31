// FUN_overlay_10__0211f3c4 - readable. matched: src/ov010/FUN_overlay_10__0211f3c4.c
/* Switch focus to the keyboard bottom bar and position its cursor on the OK button. */
#define OV_SELF_0211F3C4
#include "psz_ov010.h"

void WifiMenu_Kb_JumpToOkButton(unsigned int *kb)
{
    kb[37] = 1;
    WifiMenu_KbCursor_SetX(WifiMenu_Kb_GetActiveCursor(kb), 1);
    WifiMenu_KbCursor_SetY(WifiMenu_Kb_GetActiveCursor(kb), 0);
}
