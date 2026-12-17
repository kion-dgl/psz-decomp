// FUN_overlay_14__0211f28c - readable. matched: src/ov014/FUN_overlay_14__0211f28c.c
/* Bounds-checked setter for the keyboard cursor column index. */
#define OV_SELF_0211F28C
#include "psz_ov014.h"

void MainMenu_KbCursorSetCol(MainMenuKbCursor *cursor, int target_col)
{
    if (target_col >= 0 && target_col < cursor->width)
        cursor->col = target_col;
}
