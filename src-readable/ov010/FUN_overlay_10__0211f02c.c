// FUN_overlay_10__0211f02c - readable. matched: src/ov010/FUN_overlay_10__0211f02c.c
/* Return the key code under the active software-keyboard cursor, or 0xFFFF if unavailable. */
#define OV_SELF_0211F02C
#include "psz_ov010.h"

unsigned int WifiMenu_Kb_GetSelectedKeyCode(void *kb)
{
    WifiMenuKbCursor *cursor = WifiMenu_Kb_GetActiveCursor(kb);
    void *keyGrid = WifiMenu_Kb_GetActiveKeyGrid(kb);

    if (keyGrid)
        return WifiMenu_KbKeyGrid_GetCell(keyGrid, cursor->curX, cursor->curY);
    return 65535;
}
