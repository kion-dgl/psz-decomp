// FUN_overlay_18__02120e64 - readable. matched: src/ov018/FUN_overlay_18__02120e64.c
/* Reset a keyboard cursor to (0, 0) and update its column and row bounds. */
#define OV_SELF_02120E64
#include "psz_ov018.h"

void WirelessMenu_KbCursorSetBounds(WirelessMenuKbCursor *cursor, unsigned int col_count, unsigned int row_count)
{
    cursor->col = 0;
    cursor->row = 0;
    cursor->max_col = col_count;
    cursor->max_row = row_count;
}
