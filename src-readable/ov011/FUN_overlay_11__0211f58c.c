// FUN_overlay_11__0211f58c - readable. matched: src/ov011/FUN_overlay_11__0211f58c.c
/* Set soft keyboard cursor column if within [0, width). */
#define OV_SELF_0211F58C
#include "psz_ov011.h"

void CharCreate_KbCursorSetCol(CharCreateKbCursor *cursor, int col)
{
    if (col >= 0 && col < cursor->width)
        cursor->col = col;
}
