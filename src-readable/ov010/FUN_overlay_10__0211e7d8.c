// FUN_overlay_10__0211e7d8 - readable. matched: src/ov010/FUN_overlay_10__0211e7d8.c
/* Reset a 2D keyboard cursor to (0, 0) and store new column and row limits. */
#define OV_SELF_0211E7D8
#include "psz_ov010.h"

WifiMenuKbCursor *WifiMenu_KbCursor_SetBounds(WifiMenuKbCursor *cursor, unsigned int cols, unsigned int rows)
{
    cursor->curX = 0;
    cursor->curY = 0;
    cursor->width = cols;
    cursor->height = rows;
    return cursor;
}
