// FUN_overlay_31__0219a750 - readable. matched: src/ov031/FUN_overlay_31__0219a750.c
/* Construct the 5x5 BossMother arena grid, clearing all 25 cells and publishing instance. */
#define OV_SELF_0219A750
#include "psz_ov031.h"

void *BossMother_GridCtor(BossMotherGrid *grid)
{
    int cell;

    for (cell = 0; cell < BOSS_MOTHER_GRID_CELLS; cell++)
        grid->cells[cell] = 0;
    g_BossMother_GridInstance = grid;
    return grid;
}
