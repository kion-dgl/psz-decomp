// FUN_overlay_11__0211f59c - readable. matched: src/ov011/FUN_overlay_11__0211f59c.c
/* Set soft keyboard cursor row if within [0, height). */
#define OV_SELF_0211F59C
#include "psz_ov011.h"

void CharCreate_KbCursorSetRow(CharCreateKbCursor *cursor, int row)
{
    if (row >= 0 && row < cursor->height)
        cursor->row = row;
}
