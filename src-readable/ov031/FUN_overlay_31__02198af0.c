// FUN_overlay_31__02198af0 - readable. matched: src/ov031/FUN_overlay_31__02198af0.c
/* Enter Blade entry state: start idle track 0 and reset drop position and counters. */
#define OV031_ZERO_VEC3_RAW
#define OV_SELF_02198AF0
#include "psz_ov031.h"

void BossMother_BladeEntryEnter(BossMotherEntryState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);

    StageEvent_StartTrack(blade, blade->anim_channel, 0, BOSS_MOTHER_FX_ONE, 0);
    state->step = 0;
    state->base_pos = OV031_ZERO_VEC3_BY_RAW();
    state->elapsed = 0;
    state->countdown = 0;
}
