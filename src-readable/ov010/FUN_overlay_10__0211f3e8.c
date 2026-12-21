// FUN_overlay_10__0211f3e8 - readable. matched: src/ov010/FUN_overlay_10__0211f3e8.c
/* Set the keyboard cursor's column coordinate if it falls within [0, width). */
#define OV_SELF_0211F3E8
#include "psz_ov010.h"

void WifiMenu_KbCursor_SetX(WifiMenuKbCursor *cursor, int col)
{
    if (col >= 0 && col < cursor->width)
        cursor->curX = col;
}
