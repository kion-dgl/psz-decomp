// FUN_overlay_31__0219a7ac - readable. matched: src/ov031/FUN_overlay_31__0219a7ac.c
/* Reserve a free 5x5 arena grid cell by transitioning its state from 0 to 2. */
#define OV_SELF_0219A7AC
#include "psz_ov031.h"

void BossMother_GridReserveCell(BossMotherGrid *grid, signed char *cell_idx)
{
    if (BossMother_GridIsCellFree(grid, cell_idx) == 1)
        grid->cells[cell_idx[0]] = 2;
}
