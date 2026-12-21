// FUN_overlay_11__0211e808 - readable. matched: src/ov011/FUN_overlay_11__0211e808.c
/* Move soft keyboard cursor left one column, wrapping to the rightmost column. */
#define OV_SELF_0211E808
#include "psz_ov011.h"

void CharCreate_KbCursorMoveLeft(CharCreateKbCursor *cursor)
{
    if (cursor->col > 0)
        cursor->col = cursor->col - 1;
    else
        cursor->col = cursor->width - 1;
}
