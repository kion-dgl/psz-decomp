// FUN_overlay_31__0219a7e8 - readable. matched: src/ov031/FUN_overlay_31__0219a7e8.c
/* Release a reserved 5x5 arena grid cell by resetting state 2 back to 0. */
#define OV_SELF_0219A7E8
#include "psz_ov031.h"

void BossMother_GridReleaseReserved(BossMotherGrid *grid, signed char *cell_idx)
{
    if (BossMother_GridIsValidCell(grid, cell_idx) == 1) {
        int idx = cell_idx[0];
        if (grid->cells[idx] == 2)
            grid->cells[idx] = 0;
    }
}
