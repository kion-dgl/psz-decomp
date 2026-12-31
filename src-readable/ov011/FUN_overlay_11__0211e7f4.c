// FUN_overlay_11__0211e7f4 - readable. matched: src/ov011/FUN_overlay_11__0211e7f4.c
/* Move soft keyboard cursor down one row, wrapping to row zero. */
#define OV_SELF_0211E7F4
#include "psz_ov011.h"

void *CharCreate_KbCursorMoveDown(CharCreateKbCursor *cursor)
{
    int last_row = cursor->height - 1;
    int cur_row = cursor->row;
    if (cur_row < last_row)
        cur_row++;
    else
        cur_row = 0;
    cursor->row = cur_row;
    return cursor;
}
