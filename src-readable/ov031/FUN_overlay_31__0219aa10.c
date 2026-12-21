// FUN_overlay_31__0219aa10 - readable. matched: src/ov031/FUN_overlay_31__0219aa10.c
/* Enter Mother Core intro state: notify HUD event 8, start track 0, wait 210 frames. */
#define OV_SELF_0219AA10
#include "psz_ov031.h"

void BossMother_CoreIntroEnter(BossMotherTimedState *state)
{
    void **hud_mgr = g_BossMother_HudMgr;
    void *core;
    unsigned long long rng_val;
    unsigned int extra_frames;

    if (hud_mgr && hud_mgr[22]) {
        void *hud_child = hud_mgr[22];
        OV031_VCALL22_EVENT(hud_child, 8);
    }
    core = state->actor;
    StageEvent_StartTrack(core, 0, 0, BOSS_MOTHER_FX_ONE, 0);
    StageActor_LockFxBit(core, 1);
    rng_val = g_BossMother_PrngState[1] * g_BossMother_PrngState[0] + g_BossMother_PrngState[2];
    g_BossMother_PrngState[0] = rng_val;
    {
        unsigned int span = 1;
        if (span == 0)
            extra_frames = OV_U32(rng_val >> 32);
        else
            extra_frames = OV_U32(((rng_val >> 32) * span) >> 32);
    }
    state->timer = (extra_frames + 210) << 12;
}
