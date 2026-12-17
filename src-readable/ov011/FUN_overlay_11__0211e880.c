// FUN_overlay_11__0211e880 - readable. matched: src/ov011/FUN_overlay_11__0211e880.c
/* Write a key code into a keyboard grid cell after bounds checking. */
#define OV_SELF_0211E880
#include "psz_ov011.h"

void CharCreate_KbGridSetCell(CharCreateKbGrid *grid, int col, int row, unsigned int key_code)
{
    unsigned short *cells = grid->cells;
    unsigned int grid_w;
    if (!cells || col < 0)
        return;
    grid_w = OV_U32(grid->width);
    if (col > OV_S32(grid_w) || row < 0 || row > grid->height)
        return;
    cells[OV_U16(OV_U32(row) * grid_w + OV_U32(col))] = key_code;
}
