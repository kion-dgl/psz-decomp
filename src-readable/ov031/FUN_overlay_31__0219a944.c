// FUN_overlay_31__0219a944 - readable. matched: src/ov031/FUN_overlay_31__0219a944.c
/* Decode a validated 5x5 grid cell index into (col, row) coordinates, or (-1, -1). */
#define OV_SELF_0219A944
#include "psz_ov031.h"

void BossMother_GridCellToCoords(void *grid, const signed char *cell_idx, signed char *out_col, signed char *out_row)
{
    if (BossMother_GridIsValidCell(grid, cell_idx) == 1) {
        *out_col = *cell_idx % BOSS_MOTHER_GRID_DIM;
        *out_row = *cell_idx / BOSS_MOTHER_GRID_DIM;
    } else {
        *out_col = -1;
        *out_row = -1;
    }
}
