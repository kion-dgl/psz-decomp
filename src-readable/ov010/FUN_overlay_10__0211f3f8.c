// FUN_overlay_10__0211f3f8 - readable. matched: src/ov010/FUN_overlay_10__0211f3f8.c
/* Set the keyboard cursor's row coordinate if it falls within [0, height). */
#define OV_SELF_0211F3F8
#include "psz_ov010.h"

void WifiMenu_KbCursor_SetY(WifiMenuKbCursor *cursor, int row)
{
    if (row >= 0 && row < cursor->height)
        cursor->curY = row;
}
