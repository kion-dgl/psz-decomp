// FUN_overlay_18__02120f0c - readable. matched: src/ov018/FUN_overlay_18__02120f0c.c
/* Write a key code into a keyboard grid at (col, row) when coordinates are in range. */
#define OV_SELF_02120F0C
#include "psz_ov018.h"

void WirelessMenu_KbGridSetCell(WirelessMenuKbGrid *grid, int col, int row, unsigned int key_code)
{
    unsigned short *cells = grid->cells;
    unsigned int width;
    if (!cells || col < 0)
        return;
    width = grid->width;
    if (col > OV_INT(width) || row < 0 || row > grid->height)
        return;
    cells[OV_U16(OV_U32(row) * width + OV_U32(col))] = key_code;
}
