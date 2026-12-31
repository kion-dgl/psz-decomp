// FUN_overlay_31__02199054 - readable. matched: src/ov031/FUN_overlay_31__02199054.c
/* Enter Blade idle state: play track 0 and set a randomized 25..60 frame wait timer. */
#define OV_SELF_02199054
#include "psz_ov031.h"

void BossMother_BladeIdleEnter(BossMotherTimedState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    unsigned long long rng_val;

    StageEvent_StartTrack(blade, blade->anim_channel, 0, BOSS_MOTHER_FX_ONE, 0);
    rng_val = g_BossMother_PrngState[1] * g_BossMother_PrngState[0] + g_BossMother_PrngState[2];
    g_BossMother_PrngState[0] = rng_val;
    state->timer = (OV_U32(((rng_val >> 32) * 36ull) >> 32) + 25) << 12;
}
