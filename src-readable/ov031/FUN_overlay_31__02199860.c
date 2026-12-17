// FUN_overlay_31__02199860 - readable. matched: src/ov031/FUN_overlay_31__02199860.c
/* Release both occupied and reserved 5x5 grid cells held by this Blade. */
#define OV_SELF_02199860
#include "psz_ov031.h"

void BossMother_BladeReleaseGridCells(BossMotherBladeActor *blade)
{
    void *grid = BossMother_GridGetInstance();

    BossMother_GridReleaseOccupied(grid, &blade->cur_cell);
    BossMother_GridReleaseReserved(grid, &blade->reserved_cell);
}
