// FUN_overlay_31__0219982c - readable. matched: src/ov031/FUN_overlay_31__0219982c.c
/* Release the Blade's old 5x5 grid cell and occupy the newly selected cell. */
#define OV_SELF_0219982C
#include "psz_ov031.h"

void BossMother_BladeMoveGridCell(BossMotherBladeActor *blade, const signed char *new_cell)
{
    void *grid = BossMother_GridGetInstance();

    BossMother_GridReleaseOccupied(grid, &blade->cur_cell);
    blade->cur_cell = *new_cell;
    blade->reserved_cell = -1;
    BossMother_GridOccupyCell(grid, &blade->cur_cell);
}
