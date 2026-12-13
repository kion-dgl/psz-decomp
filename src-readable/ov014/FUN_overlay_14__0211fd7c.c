// FUN_overlay_14__0211fd7c - readable. matched: src/ov014/FUN_overlay_14__0211fd7c.c
/* Write a keycode into the 2D grid at (col, row) if within inclusive bounds. */
#define OV_SELF_0211FD7C
#include "psz_ov014.h"

void MainMenu_KbGridSetCell(MainMenuKbGrid *grid, int col, int row, unsigned int key_code)
{
    unsigned short *cells = grid->cells;
    unsigned int width;

    if (!cells || col < 0)
        return;
    width = OV_U32(grid->width);
    if (col > OV_S32(width) || row < 0 || row > grid->height)
        return;
    cells[OV_U16(OV_U32(row) * width + OV_U32(col))] = OV_U16(key_code);
}
