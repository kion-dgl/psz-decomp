// FUN_overlay_14__0211fd04 - readable. matched: src/ov014/FUN_overlay_14__0211fd04.c
/* Move keyboard cursor left one column, wrapping from column 0 to width - 1. */
#define OV_SELF_0211FD04
#include "psz_ov014.h"

void MainMenu_KbCursorMoveLeft(MainMenuKbCursor *cursor)
{
    if (cursor->col > 0)
        cursor->col--;
    else
        cursor->col = cursor->width - 1;
}
