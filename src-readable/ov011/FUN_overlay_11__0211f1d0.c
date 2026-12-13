// FUN_overlay_11__0211f1d0 - readable. matched: src/ov011/FUN_overlay_11__0211f1d0.c
/* Look up the key code currently under the active soft keyboard cursor. */
#define OV_SELF_0211F1D0
#include "psz_ov011.h"

unsigned int CharCreate_KbGetSelectedKeyCode(CharCreateKb *kb)
{
    CharCreateKbCursor *cursor = CharCreate_KbGetActiveCursor(kb);
    void *grid = CharCreate_KbGetActiveGrid(kb);
    if (grid)
        return CharCreate_KbGridGetCell(grid, cursor->col, cursor->row);
    return CHARCREATE_KB_KEY_NONE;
}
