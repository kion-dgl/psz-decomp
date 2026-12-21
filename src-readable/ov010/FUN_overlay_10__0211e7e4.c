// FUN_overlay_10__0211e7e4 - readable. matched: src/ov010/FUN_overlay_10__0211e7e4.c
/* Move the keyboard cursor up one row, wrapping to the bottom row from row 0. */
#define OV_SELF_0211E7E4
#include "psz_ov010.h"

void WifiMenu_KbCursor_MoveUp(WifiMenuKbCursor *cursor)
{
    if (cursor->curY > 0)
        cursor->curY--;
    else
        cursor->curY = cursor->height - 1;
}
