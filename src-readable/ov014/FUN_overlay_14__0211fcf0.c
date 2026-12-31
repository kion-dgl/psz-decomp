// FUN_overlay_14__0211fcf0 - readable. matched: src/ov014/FUN_overlay_14__0211fcf0.c
/* Move keyboard cursor down one row, wrapping to row 0 at the bottom edge. */
#define OV_SELF_0211FCF0
#include "psz_ov014.h"

void *MainMenu_KbCursorMoveDown(MainMenuKbCursor *cursor)
{
    int last_row = cursor->height - 1;
    int next_row = cursor->row;
    if (next_row < last_row)
        next_row++;
    else
        next_row = 0;
    cursor->row = next_row;
    return cursor;
}
