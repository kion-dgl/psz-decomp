// FUN_overlay_10__0211e818 - readable. matched: src/ov010/FUN_overlay_10__0211e818.c
/* Move the keyboard cursor right one column, wrapping to column 0 at the right edge. */
#define OV_SELF_0211E818
#include "psz_ov010.h"

WifiMenuKbCursor *WifiMenu_KbCursor_MoveRight(WifiMenuKbCursor *cursor)
{
    int lastCol = cursor->width - 1;
    int nextCol = cursor->curX;

    if (nextCol < lastCol)
        nextCol++;
    else
        nextCol = 0;
    cursor->curX = nextCol;
    return cursor;
}
