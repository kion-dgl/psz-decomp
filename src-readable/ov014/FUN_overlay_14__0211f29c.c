// FUN_overlay_14__0211f29c - readable. matched: src/ov014/FUN_overlay_14__0211f29c.c
/* Bounds-checked setter for the keyboard cursor row index. */
#define OV_SELF_0211F29C
#include "psz_ov014.h"

void MainMenu_KbCursorSetRow(MainMenuKbCursor *cursor, int target_row)
{
    if (target_row >= 0 && target_row < cursor->height)
        cursor->row = target_row;
}
