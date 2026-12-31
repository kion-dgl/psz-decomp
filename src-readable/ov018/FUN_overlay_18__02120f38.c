// FUN_overlay_18__02120f38 - readable. matched: src/ov018/FUN_overlay_18__02120f38.c
/* Read the key code stored in a keyboard grid at (col, row), returning 0xffff if invalid. */
#define OV_SELF_02120F38
#include "psz_ov018.h"

unsigned short WirelessMenu_KbGridGetCell(WirelessMenuKbGrid *grid, int col, int row)
{
    unsigned short *cells = grid->cells;
    if (!cells)
        return WIRELESSMENU_KB_KEY_NONE;
    if (col >= 0 && col <= grid->width && row >= 0 && row <= grid->height)
        return cells[OV_U16(col + row * grid->width)];
    return WIRELESSMENU_KB_KEY_NONE;
}
