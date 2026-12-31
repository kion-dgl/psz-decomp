// FUN_overlay_31__0219a914 - readable. matched: src/ov031/FUN_overlay_31__0219a914.c
/* Encode validated (col, row) coordinates into a flat 5x5 grid cell index, or -1. */
#define OV_SELF_0219A914
#include "psz_ov031.h"

int BossMother_GridCoordsToCell(void *grid, const signed char *col_ptr, const signed char *row_ptr)
{
    int col = col_ptr[0];
    int row;

    if (col < 0 || col >= BOSS_MOTHER_GRID_DIM)
        return BOSS_MOTHER_HANDLE_NONE;
    row = row_ptr[0];
    if (row < 0 || row >= BOSS_MOTHER_GRID_DIM)
        return BOSS_MOTHER_HANDLE_NONE;
    return OV_S8(row * BOSS_MOTHER_GRID_DIM + col);
}
