// FUN_overlay_11__0211e7d8 - readable. matched: src/ov011/FUN_overlay_11__0211e7d8.c
/* Set soft keyboard cursor grid bounds and reset column and row to zero. */
#define OV_SELF_0211E7D8
#include "psz_ov011.h"

void *CharCreate_KbCursorSetBounds(CharCreateKbCursor *cursor, int width, int height)
{
    cursor->col = 0;
    cursor->row = 0;
    cursor->width = width;
    cursor->height = height;
    return cursor;
}
