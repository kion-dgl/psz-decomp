// FUN_overlay_31__021999bc - readable. matched: src/ov031/FUN_overlay_31__021999bc.c
/* Select the optimal free 5x5 arena grid cell for the Blade relative to its target. */
#define OV031_CPP_VEC3_ZERO
#define OV031_CPP_MOVE_PATTERNS
#define OV031_CPP_GRID_SINGLETON_ARG
#define OV031_CPP_GRID_POS_RETVAL
#define OV031_CPP_VEC3_SUB_RETVAL
#define OV031_CPP_ACTOR_POS_VPTR
#define OV_SELF_021999BC
#include "psz_ov031.h"

#pragma always_inline on
#ifdef __cplusplus
extern "C" {
#endif
int BossMother_BladeSelectNextCell(void *blade_ptr)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, blade_ptr);
    void *ai = blade->ai_ctrl, *grid = BossMother_GridGetInstance(blade);
    BossMotherVec3Cpp target_pos;
    int dist_err, abs_err, slot;
    signed char cell_work[6];
    BossMotherMovePatternCpp *pattern;
    unsigned int is_enraged;

    cell_work[3] = -1;
    cell_work[2] = -1;
    cell_work[1] = blade->cur_cell;
    BossMother_GridCellToCoords(grid, cell_work + 1, cell_work + 3, cell_work + 2);
    is_enraged = OV031_BOOL_NEZ(blade->phase_flags & 1);
    slot = blade->blade_slot;
    if (is_enraged == 1)
        pattern = &g_BossMother_MovePatternsRage[slot];
    else
        pattern = &g_BossMother_MovePatternsNorm[slot];
    if (pattern) {
        unsigned int rot_yaw = OV_U16(blade->yaw + BOSS_MOTHER_ANGLE_EIGHTH);
        int swap_axes = 0, neg_axes = 0;
        int count, best_err, idx;

        if (rot_yaw < BOSS_MOTHER_ANGLE_QUARTER)
            neg_axes = 1;
        else if (rot_yaw < BOSS_MOTHER_ANGLE_HALF) {
            swap_axes = 1;
            neg_axes = 1;
        } else if (rot_yaw >= BOSS_MOTHER_ANGLE_THREE_QUARTER)
            swap_axes = 1;
        best_err = 0x2710000;
        target_pos = g_BossMother_ZeroVec3;
        G10_ActorGetWorldPos(OV_VPTR_AT(ai, 0x58), &target_pos);
        count = pattern->count;
        for (idx = 0; idx < count; idx++) {
            OV_PTR_AT(BossMotherGridPairCpp, cell_work, 4) = pattern->offsets[idx];
            if (swap_axes == 1) {
                signed char saved = cell_work[4];
                cell_work[4] = cell_work[5];
                cell_work[5] = saved;
            }
            if (neg_axes == 1) {
                cell_work[4] = -cell_work[4];
                cell_work[5] = -cell_work[5];
            }
            cell_work[4] = cell_work[3] + cell_work[4];
            cell_work[5] = cell_work[2] + cell_work[5];
            cell_work[0] = BossMother_GridCoordsToCell(grid, cell_work + 4, cell_work + 5);
            if (BossMother_GridIsCellFree(grid, cell_work) == 1) {
                unsigned int is_better;
                dist_err = G10_Vec3Sub(&target_pos, &BossMother_GridCellToWorldPos(grid, cell_work)).len_sq();
                dist_err -= pattern->range;
                Fx32_AbsToDst(&abs_err, &dist_err);
                dist_err = abs_err;
                is_better = (best_err > dist_err);
                if (is_better) {
                    best_err = OV031_VOLATILE_S32(dist_err);
                    cell_work[1] = cell_work[0];
                }
            }
        }
    }
    return cell_work[1];
}
#ifdef __cplusplus
}
#endif
