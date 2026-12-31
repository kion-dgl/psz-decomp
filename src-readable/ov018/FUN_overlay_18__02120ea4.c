// FUN_overlay_18__02120ea4 - readable. matched: src/ov018/FUN_overlay_18__02120ea4.c
/* Move the keyboard cursor right one column, wrapping to column 0 past the rightmost column. */
#define OV_SELF_02120EA4
#include "psz_ov018.h"

void WirelessMenu_KbCursorMoveRight(WirelessMenuKbCursor *cursor)
{
    int next_col;
    if (cursor->col < cursor->max_col - 1)
        next_col = cursor->col + 1;
    else
        next_col = 0;
    cursor->col = next_col;
}
