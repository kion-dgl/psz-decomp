// FUN_overlay_14__0211fce0 - readable. matched: src/ov014/FUN_overlay_14__0211fce0.c
/* Move keyboard cursor up one row, wrapping from row 0 to height - 1. */
#define OV_SELF_0211FCE0
#include "psz_ov014.h"

void MainMenu_KbCursorMoveUp(MainMenuKbCursor *cursor)
{
    if (cursor->row > 0)
        cursor->row--;
    else
        cursor->row = cursor->height - 1;
}
