// FUN_overlay_18__0212185c - readable. matched: src/ov018/FUN_overlay_18__0212185c.c
/* Return the key code beneath the active soft keyboard cursor, or 0xffff if no grid is active. */
#define OV_SELF_0212185C
#include "psz_ov018.h"

unsigned int WirelessMenu_KbGetSelectedKeyCode(void *kb)
{
    WirelessMenuKbCursor *cursor = WirelessMenu_KbGetActiveCursor(kb);
    void *grid = WirelessMenu_KbGetActiveGrid(kb);
    if (grid)
        return WirelessMenu_KbGridGetCell(grid, cursor->col, cursor->row);
    return WIRELESSMENU_KB_KEY_NONE;
}
