// FUN_overlay_11__0211e818 - readable. matched: src/ov011/FUN_overlay_11__0211e818.c
/* Move soft keyboard cursor right one column, wrapping to column zero. */
#define OV_SELF_0211E818
#include "psz_ov011.h"

void *CharCreate_KbCursorMoveRight(CharCreateKbCursor *cursor)
{
    int last_col = cursor->width - 1;
    int cur_col = cursor->col;
    if (cur_col < last_col)
        cur_col++;
    else
        cur_col = 0;
    cursor->col = cur_col;
    return cursor;
}
