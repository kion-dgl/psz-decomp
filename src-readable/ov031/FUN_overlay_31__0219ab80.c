// FUN_overlay_31__0219ab80 - readable. matched: src/ov031/FUN_overlay_31__0219ab80.c
/* Update Mother Core rage state: queue idle cmd 2 and track 1 once transition completes. */
#define OV_SELF_0219AB80
#include "psz_ov031.h"

void BossMother_CoreRageUpdate(BossMotherStateBase *state)
{
    void *core = state->actor;

    if (StageEvent_IsTrackEmpty(core, 0) && !BossMother_CoreAiQueueCmd(state->ai_ctrl, 2))
        StageEvent_StartTrack(core, 0, 1, BOSS_MOTHER_FX_ONE, 0);
}
