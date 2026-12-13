// FUN_overlay_31__0219aae4 - readable. matched: src/ov031/FUN_overlay_31__0219aae4.c
/* Update Mother Core multi-hit beam state: loop track 10, finish with track 11, then cmd 7. */
#define OV_SELF_0219AAE4
#include "psz_ov031.h"

void BossMother_CoreBeamUpdate(BossMotherStateBase *state)
{
    void *core = state->actor;
    BossMotherCoreAi *ai;
    int remaining;

    if (StageEvent_IsTrackEmpty(core, 0)) {
        ai = OV_PTR(BossMotherCoreAi *, state->ai_ctrl);
        remaining = --ai->repeat_count;
        if (!remaining) {
            if (!BossMother_CoreAiQueueCmd(ai, 7))
                StageEvent_StartTrack(core, 0, 1, BOSS_MOTHER_FX_ONE, 0);
        } else if (remaining == 1)
            StageEvent_StartTrack(core, 0, 11, BOSS_MOTHER_FX_ONE, 0);
        else
            StageEvent_StartTrack(core, 0, 10, BOSS_MOTHER_FX_ONE, 0);
    }
}
