// FUN_overlay_11__0211e7e4 - readable. matched: src/ov011/FUN_overlay_11__0211e7e4.c
/* Move soft keyboard cursor up one row, wrapping to the bottom row. */
#define OV_SELF_0211E7E4
#include "psz_ov011.h"

void CharCreate_KbCursorMoveUp(CharCreateKbCursor *cursor)
{
    if (cursor->row > 0)
        cursor->row = cursor->row - 1;
    else
        cursor->row = cursor->height - 1;
}
