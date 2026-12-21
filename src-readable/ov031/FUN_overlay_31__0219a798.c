// FUN_overlay_31__0219a798 - readable. matched: src/ov031/FUN_overlay_31__0219a798.c
/* Return 1 if the signed cell index lies within the valid 5x5 grid range [0..24]. */
#define OV_SELF_0219A798
#include "psz_ov031.h"

int BossMother_GridIsValidCell(void *grid, const signed char *cell_idx)
{
    int idx = cell_idx[0];

    if (idx < 0 || idx >= BOSS_MOTHER_GRID_CELLS)
        return 0;
    return 1;
}
