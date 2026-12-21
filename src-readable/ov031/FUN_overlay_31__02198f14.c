// FUN_overlay_31__02198f14 - readable. matched: src/ov031/FUN_overlay_31__02198f14.c
/* Enter Blade turn state: record start/target yaw, play turn SFX, set turn duration. */
#define OV_SELF_02198F14
#include "psz_ov031.h"

void BossMother_BladeTurnEnter(BossMotherTurnState *state)
{
    BossMotherBladeActor *blade = OV_PTR(BossMotherBladeActor *, state->actor);
    BossMotherBladeAi *ai = OV_PTR(BossMotherBladeAi *, state->ai_ctrl);
    unsigned long long rng_val;
    unsigned int extra_frames;

    state->start_yaw = blade->yaw;
    state->target_yaw = ai->target_yaw;
    StageEvent_StartTrack(blade, blade->anim_channel, 0, BOSS_MOTHER_FX_ONE, 0);
    if (state->start_yaw != state->target_yaw)
        BossMother_BladePlayTurnSfx(blade);
    rng_val = g_BossMother_PrngState[1] * g_BossMother_PrngState[0] + g_BossMother_PrngState[2];
    g_BossMother_PrngState[0] = rng_val;
    {
        unsigned int span = 1;
        if (span == 0)
            extra_frames = OV_U32(rng_val >> 32);
        else
            extra_frames = OV_U32(((rng_val >> 32) * span) >> 32);
    }
    state->duration = (extra_frames + 5) << 12;
}
