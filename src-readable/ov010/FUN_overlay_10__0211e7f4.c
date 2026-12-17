// FUN_overlay_10__0211e7f4 - readable. matched: src/ov010/FUN_overlay_10__0211e7f4.c
/* Move the keyboard cursor down one row, wrapping to row 0 at the bottom limit. */
#define OV_SELF_0211E7F4
#include "psz_ov010.h"

WifiMenuKbCursor *WifiMenu_KbCursor_MoveDown(WifiMenuKbCursor *cursor)
{
    int lastRow = cursor->height - 1;
    int nextRow = cursor->curY;

    if (nextRow < lastRow)
        nextRow++;
    else
        nextRow = 0;
    cursor->curY = nextRow;
    return cursor;
}
