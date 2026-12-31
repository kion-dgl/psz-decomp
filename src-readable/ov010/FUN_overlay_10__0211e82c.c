// FUN_overlay_10__0211e82c - readable. matched: src/ov010/FUN_overlay_10__0211e82c.c
/* Allocate a 2D halfword key-code grid and optionally populate it from a source array. */
#define OV_SELF_0211E82C
#include "psz_ov010.h"

#ifdef __cplusplus
extern "C" {
#endif
WifiMenuKbKeyGrid *WifiMenu_KbKeyGrid_Ctor(WifiMenuKbKeyGrid *grid, int cols, int rows, unsigned short *initCells)
{
    grid->cells = 0;
    grid->width = cols;
    grid->height = rows;
    unsigned int totalCells = OV_U32(cols) * OV_U32(rows);
    grid->cells = OV_PTR(unsigned short *, psz_new_array(totalCells * 2));
    if (initCells) {
        int count = cols * rows;
        for (int idx = 0; idx < count; idx++)
            grid->cells[idx] = initCells[idx];
    }
    return grid;
}
#ifdef __cplusplus
}
#endif
