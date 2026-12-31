// FUN_overlay_10__0211e808 - readable. matched: src/ov010/FUN_overlay_10__0211e808.c
/* Move the keyboard cursor left one column, wrapping to the rightmost column from 0. */
#define OV_SELF_0211E808
#include "psz_ov010.h"

void WifiMenu_KbCursor_MoveLeft(WifiMenuKbCursor *cursor)
{
    if (cursor->curX > 0)
        cursor->curX--;
    else
        cursor->curX = cursor->width - 1;
}
