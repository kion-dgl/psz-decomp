// FUN_overlay_18__02120e40 - readable. matched: src/ov018/FUN_overlay_18__02120e40.c
/* Construct a 2D keyboard cursor with its vtable, column/row bounds, and zeroed coordinates. */
#define OV_SELF_02120E40
#include "psz_ov018.h"

void *WirelessMenu_KbCursorCtor(WirelessMenuKbCursor *cursor, unsigned int col_count, unsigned int row_count)
{
    cursor->vtable = g_WirelessMenu_KbCursorVtable;
    cursor->max_col = col_count;
    cursor->max_row = row_count;
    cursor->col = 0;
    cursor->row = 0;
    return cursor;
}
