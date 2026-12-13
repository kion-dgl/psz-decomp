// FUN_overlay_31__0219a774 - readable. matched: src/ov031/FUN_overlay_31__0219a774.c
/* Return 1 if the validated 5x5 arena grid cell is currently unoccupied (state 0). */
#define OV_SELF_0219A774
#include "psz_ov031.h"

int BossMother_GridIsCellFree(BossMotherGrid *grid, signed char *cell_idx)
{
    if (BossMother_GridIsValidCell(grid, cell_idx) == 1) {
        if (!grid->cells[cell_idx[0]])
            return 1;
    }
    return 0;
}
