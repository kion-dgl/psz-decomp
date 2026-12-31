// FUN_overlay_14__0211fd14 - readable. matched: src/ov014/FUN_overlay_14__0211fd14.c
/* Move keyboard cursor right one column, wrapping to column 0 at the right edge. */
#define OV_SELF_0211FD14
#include "psz_ov014.h"

void MainMenu_KbCursorMoveRight(MainMenuKbCursor *cursor)
{
    int next_col;
    if (cursor->col < cursor->width - 1)
        next_col = cursor->col + 1;
    else
        next_col = 0;
    cursor->col = next_col;
}
