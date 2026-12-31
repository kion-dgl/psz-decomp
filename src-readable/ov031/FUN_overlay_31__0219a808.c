// FUN_overlay_31__0219a808 - readable. matched: src/ov031/FUN_overlay_31__0219a808.c
/* Release an occupied 5x5 arena grid cell by resetting state 1 back to 0. */
#define OV_SELF_0219A808
#include "psz_ov031.h"

void BossMother_GridReleaseOccupied(BossMotherGrid *grid, signed char *cell_idx)
{
    if (BossMother_GridIsValidCell(grid, cell_idx) == 1) {
        int idx = cell_idx[0];
        if (grid->cells[idx] == 1)
            grid->cells[idx] = 0;
    }
}
