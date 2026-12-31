// FUN_overlay_10__0211e880 - readable. matched: src/ov010/FUN_overlay_10__0211e880.c
/* Store a key code into a 2D keyboard key grid when coordinates are within bounds. */
#define OV_SELF_0211E880
#include "psz_ov010.h"

void WifiMenu_KbKeyGrid_SetCell(WifiMenuKbKeyGrid *grid, int col, int row, unsigned int keyCode)
{
    unsigned short *cells = grid->cells;
    unsigned int stride;

    if (!cells || col < 0)
        return;
    stride = grid->width;
    if (col > OV_S32(stride) || row < 0 || row > grid->height)
        return;
    cells[OV_U16(OV_U32(row) * stride + OV_U32(col))] = keyCode;
}
