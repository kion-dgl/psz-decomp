// FUN_overlay_31__0219a828 - readable. matched: src/ov031/FUN_overlay_31__0219a828.c
/* Permanently block a 5x5 arena grid cell (state 3) during phase 2. */
#define OV_SELF_0219A828
#include "psz_ov031.h"

void BossMother_GridBlockCell(BossMotherGrid *grid, signed char *cell_idx)
{
    if (BossMother_GridIsValidCell(grid, cell_idx) == 1)
        grid->cells[cell_idx[0]] = 3;
}
