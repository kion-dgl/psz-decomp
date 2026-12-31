// FUN_overlay_9__021209d4 - readable. matched: src/ov009/FUN_overlay_9__021209d4.c
/* Return the 4x3 filter grid cell descriptor for the current row and column, or the fallback cell. */
#define OV_SELF_021209D4
#include "psz_ov009.h"

void *OptionMenu_FilterMenuGetCell(int *menu)
{
    int grid_row = menu[1];

    if (grid_row >= 0 && grid_row < 4) {
        int grid_col = menu[14];

        if (grid_col >= 0 && grid_col < 3)
            return &g_OptionMenu_FilterCellGrid[grid_row][grid_col];
    }
    return &g_OptionMenu_FallbackFilterCell;
}
