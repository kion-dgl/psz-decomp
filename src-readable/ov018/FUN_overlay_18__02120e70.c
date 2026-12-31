// FUN_overlay_18__02120e70 - readable. matched: src/ov018/FUN_overlay_18__02120e70.c
/* Move the keyboard cursor up one row, wrapping to the bottom row from row 0. */
#define OV_SELF_02120E70
#include "psz_ov018.h"

void WirelessMenu_KbCursorMoveUp(WirelessMenuKbCursor *cursor)
{
    if (cursor->row > 0)
        cursor->row = cursor->row - 1;
    else
        cursor->row = cursor->max_row - 1;
}
