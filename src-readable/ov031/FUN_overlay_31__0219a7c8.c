// FUN_overlay_31__0219a7c8 - readable. matched: src/ov031/FUN_overlay_31__0219a7c8.c
/* Occupy a reserved 5x5 arena grid cell by transitioning its state from 2 to 1. */
#define OV_SELF_0219A7C8
#include "psz_ov031.h"

void BossMother_GridOccupyCell(BossMotherGrid *grid, signed char *cell_idx)
{
    if (BossMother_GridIsValidCell(grid, cell_idx) == 1) {
        int idx = cell_idx[0];
        if (grid->cells[idx] == 2)
            grid->cells[idx] = 1;
    }
}
