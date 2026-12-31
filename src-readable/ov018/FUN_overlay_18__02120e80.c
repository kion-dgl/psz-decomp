// FUN_overlay_18__02120e80 - readable. matched: src/ov018/FUN_overlay_18__02120e80.c
/* Move the keyboard cursor down one row, wrapping to row 0 past the bottom row. */
#define OV_SELF_02120E80
#include "psz_ov018.h"

void WirelessMenu_KbCursorMoveDown(WirelessMenuKbCursor *cursor)
{
    int next_row;
    if (cursor->row < cursor->max_row - 1)
        next_row = cursor->row + 1;
    else
        next_row = 0;
    cursor->row = next_row;
}
