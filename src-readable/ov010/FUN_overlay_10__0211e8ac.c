// FUN_overlay_10__0211e8ac - readable. matched: src/ov010/FUN_overlay_10__0211e8ac.c
/* Read a key code from a 2D keyboard key grid, returning 0xFFFF when out of bounds. */
#define OV_SELF_0211E8AC
#include "psz_ov010.h"

unsigned short WifiMenu_KbKeyGrid_GetCell(WifiMenuKbKeyGrid *grid, int col, int row)
{
    unsigned short *cells = grid->cells;

    if (cells == 0)
        return 0xffff;
    if (col >= 0 && col <= grid->width && row >= 0 && row <= grid->height)
        return cells[OV_U16(col + row * grid->width)];
    return 0xffff;
}
