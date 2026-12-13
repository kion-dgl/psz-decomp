// FUN_overlay_14__0211fda8 - readable. matched: src/ov014/FUN_overlay_14__0211fda8.c
/* Read the keycode at (col, row) in the 2D grid, or return 0xFFFF if out of bounds. */
#define OV_SELF_0211FDA8
#include "psz_ov014.h"

unsigned short MainMenu_KbGridGetCell(MainMenuKbGrid *grid, int col, int row)
{
    unsigned short *cells = grid->cells;
    if (cells == 0)
        return MAINMENU_KB_KEY_NONE;
    if (col >= 0 && col <= grid->width && row >= 0 && row <= grid->height)
        return cells[OV_U16(col + row * grid->width)];
    return MAINMENU_KB_KEY_NONE;
}
