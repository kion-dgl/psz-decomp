// FUN_overlay_31__021990f4 - readable. matched: src/ov031/FUN_overlay_31__021990f4.c
/* Enter Blade jump state: resolve destination grid cell world position and start takeoff. */
#define OV_SELF_021990F4
#include "psz_ov031.h"

void BossMother_BladeJumpEnter(BossMotherJumpState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    BossMotherBladeAi *ai = OV_PTR(BossMotherBladeAi *, state->ai_ctrl);
    void *grid = g_BossMother_GridInstance;
    BossMotherVec3 dest_pos;

    if (!grid) {
        if (!(g_BossMother_GridInitGuard & 1)) {
            BossMother_GridCtor(g_BossMother_GridStorage);
            crt_register_atexit(g_BossMother_GridStorage, g_BossMother_GridDtorThumb, g_BossMother_GridAtExitNodeA);
            g_BossMother_GridInitGuard |= 1;
        }
        grid = g_BossMother_GridStorage;
    }
    state->target_cell = ai->target_cell;
    if (state->target_cell != blade->cur_cell) {
        state->start_pos = blade->pos;
        state->step = 0;
        state->elapsed = 0;
        StageEvent_StartTrack(blade, blade->anim_channel, 1, BOSS_MOTHER_FX_ONE, 0);
        BossMother_BladePlayRiseSfx(blade);
    } else
        state->step = 3;
    BossMother_GridCellToWorldPos(&dest_pos, grid, &state->target_cell);
    state->end_pos = dest_pos;
}
