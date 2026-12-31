// FUN_overlay_11__0211e8ac - readable. matched: src/ov011/FUN_overlay_11__0211e8ac.c
/* Read a key code from a keyboard grid cell, returning 0xffff if out of bounds. */
#define OV_SELF_0211E8AC
#include "psz_ov011.h"

unsigned short CharCreate_KbGridGetCell(CharCreateKbGrid *grid, int col, int row)
{
    unsigned short *cells = grid->cells;
    if (!cells)
        return CHARCREATE_KB_KEY_NONE;
    if (col >= 0 && col <= grid->width && row >= 0 && row <= grid->height)
        return cells[OV_U16(col + row * grid->width)];
    return CHARCREATE_KB_KEY_NONE;
}
