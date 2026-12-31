// FUN_overlay_31__02199f50 - readable. matched: src/ov031/FUN_overlay_31__02199f50.c
/* Spawn floor hazard pillars on 5x5 grid cells matching the Blade's rotated pattern. */
#define OV_SELF_02199F50
#include "psz_ov031.h"

void BossMother_BladeSpawnPillarGrid(BossMotherBladeActor *blade)
{
    const BossMotherGridPattern *pattern;
    void *grid;
    signed char base_col, base_row, cur_cell, target_cell;
    BossMotherGridOffset step;
    int swap_axes, neg_axes, count, idx;
    unsigned short rot_yaw;
    BossMotherVec3 cell_pos;

    if (OV031_BOOL_EQ1(blade->phase_flags & 1))
        pattern = &g_BossMother_PillarPatternRage;
    else
        pattern = &g_BossMother_PillarPatternNorm;

    if (pattern) {
        grid = BossMother_GridGetInstance();
        base_col = -1;
        base_row = -1;
        cur_cell = blade->cur_cell;
        BossMother_GridCellToCoords(grid, &cur_cell, &base_col, &base_row);

        rot_yaw = OV_U16(blade->yaw + BOSS_MOTHER_ANGLE_EIGHTH);
        swap_axes = 0;
        neg_axes = 0;

        if (rot_yaw < BOSS_MOTHER_ANGLE_QUARTER)
            neg_axes = 1;
        else if (rot_yaw < BOSS_MOTHER_ANGLE_HALF) {
            swap_axes = 1;
            neg_axes = 1;
        } else if (rot_yaw >= BOSS_MOTHER_ANGLE_THREE_QUARTER)
            swap_axes = 1;

        count = pattern->count;
        for (idx = 0; idx < count; idx++) {
            step = pattern->offsets[idx];
            if (swap_axes == 1) {
                signed char saved = step.col;
                step.col = step.row;
                step.row = saved;
            }
            if (neg_axes == 1) {
                step.col = -step.col;
                step.row = -step.row;
            }
            step.col = OV_S8(base_col + step.col);
            step.row = OV_S8(base_row + step.row);
            target_cell = OV_S8(BossMother_GridCoordsToCell(grid, &step.col, &step.row));
            if (BossMother_GridIsValidCell(grid, &target_cell) == 1) {
                BossMother_GridCellToWorldPos(&cell_pos, grid, &target_cell);
                BossMother_BladeSpawnPillarFx(blade, &cell_pos, pattern->hit_value);
            }
        }
    }
}
