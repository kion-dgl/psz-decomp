// FUN_overlay_10__0211e7b4 - readable. matched: src/ov010/FUN_overlay_10__0211e7b4.c
/* Construct a 2D keyboard cursor with its vtable, grid dimensions, and zeroed coordinates. */
#define OV_SELF_0211E7B4
#include "psz_ov010.h"

WifiMenuKbCursor *WifiMenu_KbCursor_Ctor(WifiMenuKbCursor *cursor, unsigned int cols, unsigned int rows)
{
    cursor->vtable = OV_U32(g_WifiMenu_KbCursorVtable);
    cursor->width = cols;
    cursor->height = rows;
    cursor->curX = 0;
    cursor->curY = 0;
    return cursor;
}
