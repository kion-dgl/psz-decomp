// FUN_overlay_31__0219a844 - readable. matched: src/ov031/FUN_overlay_31__0219a844.c
/* Convert a 5x5 arena grid cell index into its world-space 3D coordinates. */
#define OV_SELF_0219A844
#include "psz_ov031.h"

#ifdef __cplusplus
extern "C" {
#endif
void BossMother_GridCellToWorldPos(void *out_pos, void *grid, const signed char *cell_idx)
{
    signed char coords[2];
    BossMotherUVec3 local_pos;
    int scaled_col, col_fx, zero_y, scaled_row, row_fx;
    const int *zero_ptr, *row_ptr;
    BossMotherGridCfg *cfg;

    coords[1] = -1;
    coords[0] = -1;
    BossMother_GridCellToCoords(grid, cell_idx, &coords[1], &coords[0]);
    row_fx = OV031_INT_TO_FX_F(coords[0]);
    zero_y = 0;
    row_ptr = &row_fx;
    zero_ptr = &zero_y;
    col_fx = OV031_INT_TO_FX_F(coords[1]);
    Fx32_MulToDst(&scaled_col, &g_BossMother_GridScaleCol[0], &col_fx);
    Fx32_MulToDst(&scaled_row, &g_BossMother_GridScaleRow[0], row_ptr);
    Vec3_CopyFromPtrs(&local_pos, &scaled_col, zero_ptr, &scaled_row);
    cfg = OV_PTR(BossMotherGridCfg *, g_BossMother_GridScaleCol - 1);
    vec3_set(out_pos, local_pos.x + cfg->off_x, local_pos.y + cfg->off_y, local_pos.z + cfg->off_z);
}
#ifdef __cplusplus
}
#endif
